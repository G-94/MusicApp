#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>
#include <QDir>

#include "musicapi.h"

#include "playerservice.h"
#include "localsearchservice.h"
#include "searchservice.h"

#include "artistsservice.h"
#include "collectionservice.h"
#include "albumservice.h"
#include "genreservice.h"
#include "radioservice.h"

#include "userdatamanager.h"
#include "filemanager.h"

int main(int argc, char *argv[])
{

#if true

    QGuiApplication a(argc, argv);

    /*
     *
     *  TODO: DONT FPRGET TO DO MAKE NORMAL SAVE PATH ON LOADING APP
     *
    */

    QQmlApplicationEngine engine;
    engine.loadFromModule("MusicApp", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;

    return a.exec();
#endif

    return 0;
}