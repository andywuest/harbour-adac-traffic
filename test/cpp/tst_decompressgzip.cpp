/**
 * harbour-adac-traffic - Sailfish OS Version
 * Copyright © 2024 Andreas Wüst (andreas.wuest.freelancer@gmail.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */
#include <QtTest>

#include "adacbackend.h"

class WatchlistTests : public QObject
{
    Q_OBJECT

private slots:
    void plainDataIsReturnedUnchanged();
    void emptyDataIsReturnedUnchanged();
    void truncatedGzipHeaderIsReturnedUnchanged();
    void gzipDataIsDecompressed();
    void largeGzipDataIsDecompressed();
    void invalidGzipDataIsReturnedUnchanged();
};

void WatchlistTests::plainDataIsReturnedUnchanged()
{
    const QByteArray plain("{\"status\":\"ok\"}");
    QCOMPARE(ADACBackend::decompressGzip(plain), plain);
}

void WatchlistTests::emptyDataIsReturnedUnchanged()
{
    QCOMPARE(ADACBackend::decompressGzip(QByteArray()), QByteArray());
}

void WatchlistTests::truncatedGzipHeaderIsReturnedUnchanged()
{
    const QByteArray truncated(1, char(0x1f));
    QCOMPARE(ADACBackend::decompressGzip(truncated), truncated);
}

void WatchlistTests::gzipDataIsDecompressed()
{
    QByteArray payload;
    payload.append("ADAC traffic payload");
    payload.append('\0');
    payload.append("with binary data");

    const QByteArray compressed = QByteArray::fromBase64(
        "H4sIAAAAAAAC/3N0cXRWKClKTEvLTFYoSKzMyU9MYSjPLMlQSMrMSyyqVEhJLEkEAMFAnLolAAAA");
    QVERIFY(!compressed.isEmpty());
    QVERIFY(static_cast<unsigned char>(compressed.at(0)) == 0x1f);
    QVERIFY(static_cast<unsigned char>(compressed.at(1)) == 0x8b);

    QCOMPARE(ADACBackend::decompressGzip(compressed), payload);
}

void WatchlistTests::largeGzipDataIsDecompressed()
{
    QByteArray payload;
    for (int i = 0; i < 2000; ++i) {
        payload.append("ADAC traffic payload ");
    }
    QVERIFY(payload.size() > 16384);

    const QByteArray compressed = QByteArray::fromBase64(
        "H4sIAAAAAAAC/+3IwQmAMBAAsFVulcMuclQKBUERP27fOQrJM9nyiO+tMWaPp/7rrjNSSimllFJKKaWUUkoppZRSSimllFJKKaWUUkoppZRSSimllFJKKaWUUkoppZRSSimllFJKKaWUUkoppZRSSimllFJKKaWUUkoppZRSSimllFJKKaWUUkoppZRSSimllFJKKaWUUso9cwGQ5qmTEKQAAA==");
    QVERIFY(!compressed.isEmpty());
    QCOMPARE(ADACBackend::decompressGzip(compressed), payload);
}

void WatchlistTests::invalidGzipDataIsReturnedUnchanged()
{
    QByteArray invalid;
    invalid.append(char(0x1f));
    invalid.append(char(0x8b));
    invalid.append("this is not a valid gzip stream");

    QCOMPARE(ADACBackend::decompressGzip(invalid), invalid);
}

QTEST_MAIN(WatchlistTests)

#include "tst_decompressgzip.moc"
