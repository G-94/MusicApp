#ifndef SEARCHSERVICE_H
#define SEARCHSERVICE_H

#include <QObject>

namespace Search {

class SearchService : public QObject
{
    Q_OBJECT
public:
    explicit SearchService(QObject *parent = nullptr);

signals:
};

}

#endif // SEARCHSERVICE_H
