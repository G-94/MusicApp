#ifndef CONFIG_H
#define CONFIG_H

#include <QString>
#include <QStringLiteral>

namespace HTTP_Literals {

inline const QString SOURCE_URL_ADDITIONAL = QStringLiteral("https://rum.hitmotop.com/");

inline const QString QUERY_BASE = QStringLiteral("https://rum.hitmotop.com/search");
inline const QString GENRE_BASE = QStringLiteral("https://rum.hitmotop.com/genre/");
inline const QString COLLECTION_BASE = QStringLiteral("https://rum.hitmotop.com/collection/");
inline const QString ALBUM_BASE = QStringLiteral("https://rum.hitmotop.com/album/");
inline const QString ARTISTS_BASE = QStringLiteral("https://rum.hitmotop.com/artist/");
inline const QString COLLECTIONS_BASE = QStringLiteral("https://rum.hitmotop.com/collections");

inline const QString PAGE_BASE = QStringLiteral("/start/");
inline constexpr int PAGE_STEP = 48;

inline const QString RADIO_BASE = QStringLiteral("https://rum.hitmotop.com/radio");
inline constexpr int MAX_RADIOS = 700;

inline const QString EMPTY_PAGE_STR = QStringLiteral("---");

}

namespace Codes_Literals {

inline const QString INVALID_URL = QStringLiteral("InvalidUrl");
inline const QString EMIT_ERROR = QStringLiteral("EmitError");
inline const QString REPLY_ERROR = QStringLiteral("ReplyError");
inline const QString PARSE_ERROR = QStringLiteral("ParseError");

}

namespace User_Data {

inline constexpr int MAX_FAMILIAR_TRACKLIST_SIZE = 5000;
inline constexpr int FAMILIAR_TRACKLIST_TRIM_COUNT = 100;

}

#endif // CONFIG_H