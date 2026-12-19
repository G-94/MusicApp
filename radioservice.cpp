#include "radioservice.h"

Service::RadioService::RadioService(Api::MusicApi* api, QObject *parent)
    : QObject{parent}, api_{api}
{}

void Service::RadioService::loadRadios()
{
    QObject::connect(api_, &Api::MusicApi::radiosListLoaded, this,
        [this](std::shared_ptr<QVector<Radio::RadioItem>> result) {
            if (result)
                emit radiosListLoaded(result);
    });

    api_->getRadios();
}