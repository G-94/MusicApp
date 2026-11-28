#include "FileManager.h"

User_Data::FileManager::FileManager(const QString &save_path, QObject *parent) :
    QObject(parent), save_path_(save_path), manager_(new QNetworkAccessManager(this))
{}

void User_Data::FileManager::download(const QUrl &url)
{
    QNetworkRequest request(url);
    QNetworkReply* reply = manager_->get(request);

    QObject::connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        QSaveFile file(save_path_);
        if (not file.open(QIODevice::WriteOnly)) {
            emit downloadError(file.errorString());
            return;
        }

        if (file.write(reply->readAll()) == -1) {
            file.cancelWriting();
            emit downloadError(file.errorString());
            return;
        }

        if (not file.commit()) {
            emit downloadError(file.errorString());
            return;
        }

        emit downloadFinished();
    });
}

void User_Data::FileManager::remove(const QString &file_name)
{
    QString full_path = QDir(save_path_).filePath(file_name);

    QFile file(full_path);
    if (not file.exists()) {
        emit removeError(file.errorString());
        return;
    }

    if (not file.remove()) {
        emit removeError(file.errorString());
        return;
    }

    emit removeFinished();
}