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
#include "adacbackend.h"
#include "constants.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QStringList>
#include <QUrlQuery>

#include <cstring>
#include <zlib.h>

QByteArray ADACBackend::decompressGzip(const QByteArray &data) {
  // only gzip data carries the magic bytes 0x1f 0x8b - this also prevents
  // double decompression in case QNetworkReply already handled it
  if (data.size() < 2 || static_cast<unsigned char>(data.at(0)) != 0x1f ||
      static_cast<unsigned char>(data.at(1)) != 0x8b) {
    return data;
  }

  z_stream stream;
  std::memset(&stream, 0, sizeof(stream));
  stream.next_in =
      reinterpret_cast<Bytef *>(const_cast<char *>(data.constData()));
  stream.avail_in = static_cast<uInt>(data.size());

  // 15 window bits + 16 for gzip decoding
  if (inflateInit2(&stream, 15 + 16) != Z_OK) {
    qWarning() << "ADACBackend: could not initialize gzip decompression";
    return data;
  }

  QByteArray result;
  char buffer[16384];
  int status;
  do {
    stream.next_out = reinterpret_cast<Bytef *>(buffer);
    stream.avail_out = sizeof(buffer);
    status = inflate(&stream, Z_NO_FLUSH);
    if (status != Z_OK && status != Z_STREAM_END) {
      qWarning() << "ADACBackend: could not decompress gzip data:" << status;
      inflateEnd(&stream);
      return data;
    }
    result.append(buffer, sizeof(buffer) - stream.avail_out);
  } while (status != Z_STREAM_END);

  inflateEnd(&stream);
  return result;
}

ADACBackend::ADACBackend(QNetworkAccessManager *manager, QObject *parent) : QObject(parent)
{
  qDebug() << "Initializing ADAC Traffic Backend...";
  this->manager = manager;
}

ADACBackend::~ADACBackend() {
  qDebug() << "Shutting down ADAC Traffic Backend...";
}

void ADACBackend::getTrafficData(const QString country, const QString state, const QString streetName, bool showConstructionSites, int page) {
 qDebug() << "ADACBackend::getTrafficData";

 QNetworkReply *reply = executeGetRequest(QUrl(ADAC_URL), country, state, streetName, showConstructionSites, page);

 connectErrorSlot(reply);
 connect(reply, SIGNAL(finished()), this, SLOT(handleGetTrafficDataFinished()));
}

void ADACBackend::handleGetTrafficDataFinished() {
  qDebug() << "ADACBackend::handleGetIncidentsFinished";
  QNetworkReply *reply = qobject_cast<QNetworkReply *>(sender());
  reply->deleteLater();
  if (reply->error() != QNetworkReply::NoError) {
    return;
  }

  QByteArray searchReply = decompressGzip(reply->readAll());
  QJsonDocument jsonDocument = QJsonDocument::fromJson(searchReply);
  if (jsonDocument.isObject()) {
    emit getTrafficDataResultAvailable(processSearchResult(searchReply));
  } else {
    qDebug() << "not a json object !";
  }
}

QString ADACBackend::processSearchResult(QByteArray searchReply) {
    return QString(searchReply);
}

QNetworkReply *ADACBackend::executePostRequest(const QUrl &url, const QString country, const QString state, const QString streetName, bool showConstructionSites, int page) {
  qDebug() << "ADACBackend::executePostRequest " << url;
  qDebug() << "country : " << country;
  qDebug() << "federalState : " << state;
  qDebug() << " streetName : " << streetName;
  qDebug() << " showConstructionSites : " << showConstructionSites;
  qDebug() << " page : " << page;

  QNetworkRequest request(url);
  request.setHeader(QNetworkRequest::UserAgentHeader, USER_AGENT);
  request.setHeader(QNetworkRequest::ContentTypeHeader, MIME_TYPE_JSON);
  request.setRawHeader("Accept-Encoding", "gzip");
  request.setRawHeader("Origin", "https://www.adac.de");

  QString postBody(ADAC_POST_BODY);

  QString postBodyString = postBody.arg(country, state, streetName, QString::number(page), ADAC_SHA256_HASH);

  QByteArray finalPostBody = postBodyString.toUtf8();

  qDebug() << "body : " << postBodyString;

  return manager->post(request, finalPostBody);
}

QNetworkReply *ADACBackend::executeGetRequest(const QUrl &url, const QString country, const QString state, const QString streetName, bool showConstructionSites, int page) {
  qDebug() << "ADACBackend::executeGetRequest " << url;
  qDebug() << "country : " << country;
  qDebug() << "federalState : " << state;
  qDebug() << " streetName : " << streetName;
  qDebug() << " showConstructionSites : " << showConstructionSites;
  qDebug() << " page : " << page;

  QUrl requestUrl(QString::fromUtf8(ADAC_GET_URL));
  QUrlQuery query(requestUrl);
  QStringList queryItems;

  for (auto item : query.queryItems()) {
    item.second.replace("{country}", country);
    item.second.replace("{state}", state);
    item.second.replace("{street}", streetName);
    item.second.replace("{pageNumber}", QString::number(page));
    item.second.replace("{sha256Hash}", ADAC_SHA256_HASH);
    queryItems << item.first + "=" +
                      QString::fromUtf8(QUrl::toPercentEncoding(item.second));
  }
  requestUrl.setQuery(queryItems.join("&"), QUrl::TolerantMode);

  qDebug() << "url : " << requestUrl.toString(QUrl::FullyEncoded);

  QNetworkRequest request{requestUrl};
  request.setHeader(QNetworkRequest::UserAgentHeader, USER_AGENT);
  request.setHeader(QNetworkRequest::ContentTypeHeader, MIME_TYPE_JSON);
  request.setRawHeader("Accept-Encoding", "gzip");
  request.setRawHeader("Origin", "https://www.adac.de");
  request.setRawHeader("apollo-require-preflight", "true");

  return manager->get(request);
}

void ADACBackend::connectErrorSlot(QNetworkReply *reply) {
  // connect the error and also emit the error signal via a lambda expression
  connect(reply,
          static_cast<void (QNetworkReply::*)(QNetworkReply::NetworkError)>(
              &QNetworkReply::error),
          [=](QNetworkReply::NetworkError error) {
            reply->deleteLater();
            qWarning() << "ADACBackend::connectErrorSlot:"
                       << static_cast<int>(error) << reply->errorString()
                       << reply->readAll();
            emit requestError(
                "Return code: " + QString::number(static_cast<int>(error)) +
                " - " + reply->errorString());
          });
}
