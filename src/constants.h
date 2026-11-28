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
#ifndef CONSTANTS_H
#define CONSTANTS_H

const char MIME_TYPE_JSON[] = "application/json";
const char USER_AGENT[] = "Mozilla/5.0 (X11; Linux x86_64; rv:132.0) Gecko/20100101 Firefox/132.0";
const char ADAC_URL[] = "https://www.adac.de/bff";

const char ADAC_SHA256_HASH[] = "8dac4f1d4f95b29d1e44052f9d0ab45856e088c4523d652031abcf8346e2d7e7";

const char ADAC_POST_BODY[] = R"(
{
  "operationName": "TrafficNews",
  "variables": {
    "filter": {
      "country": "%1",
      "federalState": "%2",
      "highway": "%3",
      "pageNumber": %4
    }
  },
  "extensions": {
    "clientLibrary": {
      "name": "@apollo/client",
      "version": "4.1.9"
    },
    "persistedQuery": {
      "version": 1,
      "sha256Hash": "%5"
    }
  }
}
)";

const char ADAC_GET_URL[] =
    R"(https://www.adac.de/bff/?operationName=TrafficNews&variables={"filter":{"country":"{country}","federalState":"{state}","highway":"{street}","pageNumber":{pageNumber}}})"
    R"(&extensions={"clientLibrary":{"name":"@apollo/client","version":"4.1.9"},"persistedQuery":{"version":1,"sha256Hash":"{sha256Hash}"}})";

#endif // CONSTANTS_H
