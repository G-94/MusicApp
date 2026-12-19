#include "helperfunctions.h"

qint64 Helper::castTextDurationToInt(const QString &duration) noexcept
{
    QList<QStringView> parts = QStringView(duration).split(':');
    try {
        return parts.at(0).toInt() * 60 + parts.at(1).toInt();
    } catch (...) {
        return 0;
    }
}

QString Helper::castDurationToString(qint64 dur) noexcept
{
    if (dur <= 0) return "0:00";

    const qint64 sec = dur / 1000;
    const qint64 m = sec / 60;
    const qint64 s = sec % 60;

    return QString::number(m) + ":" + (s < 10 ? "0" : "") + QString::number(s);
}

QJsonObject Helper::parseJsonStr(const QString &jsonText)
{
    QString cleaned = jsonText;
    cleaned.replace("&quot;", "\"");
    cleaned.replace("&#39;", "'");
    cleaned.replace("&amp;", "&");

    QJsonParseError jsonError{};
    QJsonDocument doc = QJsonDocument::fromJson(cleaned.toUtf8(), &jsonError);

    if (jsonError.error != QJsonParseError::NoError) {
        throw AppExceptions::ParseDataException("JsonError");
    }

    if (not doc.isObject()) {
        throw AppExceptions::ParseDataException("JsonNotAnObject");
    }

    return doc.object();
}

QString Helper::checkSourceUrl(QString url)
{
    if (not url.startsWith(HTTP_Literals::SOURCE_URL_ADDITIONAL)) {
        url.prepend(HTTP_Literals::SOURCE_URL_ADDITIONAL);
    }
    return url;
}

QString Helper::getOnlyNumericFromStr(const QString &str)
{
    QString result;
    for (const QChar c : str) {
        if (c.isNumber()) {
            result += c;
        }
    }

    return result;
}