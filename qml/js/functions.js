.pragma library

Qt.include('constants.js');

function log(message) {
    if (loggingEnabled && message) {
        console.log(message);
    }
}

function countryToIsoCode(countryName) {
    if (countryName) {
        if ("Deutschland" === countryName) {
            return "de";
        }
        if ("Schweiz" === countryName) {
            return "ch";
        }
    }
    return "de"; // fallback "de", if we have no countryName
}

function hasStreetIcon(country, street) {
    if (street && street.length > 0) {
        if (street.substring(0, 1) === "I" || street.substring(0, 1) === "L" || street.substring(0, 2) === "GM"
                || street.substring(0, 1) === "K" || street.substring(0, 2) === "GF" || street.substring(0, 2) === "GN"
                || street.substring(0, 1) === "S" || street.substring(0, 2) === "GD" || street.substring(0, 2) === "GS"
                || street.substring(0, 2) === "GO" || street.substring(0, 2) === "MN" || street.substring(0, 2) === "GH"
                || street.substring(0, 3) === "B4R" || street.substring(0, 3) === "GGA") {
            return false;
        }
        return true;
    }
    return false;
}

function determineIconPath(country, street) {
    if (!hasStreetIcon(country, street)) {
        return "../icons/empty.svg";
    }
    return "../icons/" + countryToIsoCode(country) + "/" + street.toLowerCase() + ".svg";
}

// TODO vollstaending??
function determineHeadlineText(headlineDirection) {
    if (!headlineDirection)
        return "";
    if (headlineDirection.from && headlineDirection.to)
        return headlineDirection.from + " \u2192 " + headlineDirection.to;
    return headlineDirection.from || headlineDirection.to || "";
}

// TODO remove me
function determineHeadlineTextOld(headline, street) {
    var result = "";
    if (street.substring(0, 1) === "I" || street.substring(0, 2) === "GM" || street.substring(0, 2) === "GN"
            || street.substring(0, 1) === "K" || street.substring(0, 2) === "GF"
            || street.substring(0, 1) === "S" || street.substring(0, 2) === "GD"
            || street.substring(0, 2) === "GS" || street.substring(0, 2) === "GO"
            || street.substring(0, 2) === "MN" || street.substring(0, 2) === "GH"
            || street.substring(0, 3) === "B4R" || street.substring(0, 3) === "GGA") {
        result += street + " - ";
    }
    // TODO -> better icon for pointer
    return result += (headline.text ? headline.text : headline.from + " \u2192 " + headline.to);
}

// TODO vollstaending??
function determineIncidentTypeIconPath(defaultImageUrls) {
    var incidentType = "";
    if (defaultImageUrls && defaultImageUrls.length > 0) {
        var imageUrl = defaultImageUrls[0].toLowerCase();
        if (imageUrl.indexOf('stau') !== -1 || imageUrl.indexOf('verkehr') !== -1) {
            incidentType = "stau";
        } else if (imageUrl.indexOf('baustelle') !== -1) {
            incidentType = "baustelle";
        } else if (imageUrl.indexOf('sperrung') !== -1) {
            incidentType = "vollsperrung";
        } else if (imageUrl.indexOf('map') !== -1 || imageUrl.indexOf('verkehrsmeldung') !== -1) {
            incidentType = "verkehrsmeldung";
        }
    }
    if (incidentType === "") {
        return "";
    }
    return "../icons/type/" + incidentType.toLowerCase() + ".png";
}

// TODO removeme
function determineIncidentTypeIconPathOld(incidentType) {
    return "../icons/type/" + incidentType.toLowerCase() + ".png";
}

function resolveCountryName(countryId) {
    switch(countryId) {
    case 0: return qsTr("Germany");
    case 1: return qsTr("Austria");
    case 2: return qsTr("Switzerland");
    case 3: return qsTr("Italy");
    }
}
