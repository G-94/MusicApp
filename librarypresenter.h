#ifndef LIBRARYPRESENTER_H
#define LIBRARYPRESENTER_H

#include <QObject>
#include <QQmlEngine>

namespace Presenters {

class LibraryPresenter final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
public:
    explicit LibraryPresenter(QObject *parent = nullptr);

signals:
};

}

#endif // LIBRARYPRESENTER_H