/*

-------------------------------------------------------------------------

    RadioService is used to make
        only radio queries to api

-------------------------------------------------------------------------

*/

#ifndef RADIOSERVICE_H
#define RADIOSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>

#include "musicapi.h"
#include "radioitem.h"

namespace Service {

class RadioService final : public QObject
{
    Q_OBJECT
public:
    explicit RadioService(Api::MusicApi* api, QObject *parent = nullptr);

    // async online loader
    void loadRadios();

private:

    Api::MusicApi* api_;

signals:

    void radiosListLoaded(std::shared_ptr<QVector<Radio::RadioItem>> result);
    void error(QString msg);
};

}

#endif // RADIOSERVICE_H