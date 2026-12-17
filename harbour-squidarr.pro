# NOTICE:
#
# Application name defined in TARGET has a corresponding QML filename.
# If name defined in TARGET is changed, the following needs to be done
# to match new name:
#   - corresponding QML filename must be changed
#   - desktop icon filename must be changed
#   - desktop filename must be changed
#   - icon definition filename in desktop file must be changed
#   - translation filenames have to be changed

# The name of your application
TARGET = harbour-squidarr

CONFIG += sailfishapp

SOURCES += src/harbour-squidarr.cpp \
    src/api.cpp \
    src/apiworker.cpp \
    src/app.cpp \
    src/commands/command.cpp \
    src/commands/radarrloadindexercommand.cpp \
    src/forms/form.cpp \
    src/forms/nullform.cpp \
    src/logger.cpp \
    src/models/apiinfomodel.cpp \
    src/models/arrtype.cpp \
    src/models/radarrindexer.cpp \
    src/models/radarrindexerfield.cpp \
    src/models/radarrindexerfields.cpp \
    src/models/radarrindexerfieldselectoption.cpp \
    src/models/radarrindexerfieldselectoptions.cpp \
    src/models/radarrindexeslistmodel.cpp \
    src/models/radarrindexlistitem.cpp \
    src/models/radarrmovieimage.cpp \
    src/models/radarrmovieimages.cpp \
    src/models/radarrmovielistitem.cpp \
    src/models/radarrmovieslistmodel.cpp \
    src/models/requestinfo.cpp \
    src/services/authservice.cpp \
    src/services/cachestorage.cpp \
    src/services/commandrunner.cpp \
    src/services/postercache.cpp \
    src/services/radarrindexerservice.cpp \
    src/services/radarrmovieservice.cpp \
    src/settings.cpp

DISTFILES += qml/harbour-squidarr.qml \
    qml/components/Badge.qml \
    qml/components/FullPageRequestProgress.qml \
    qml/components/RadArrIndexerListItem.qml \
    qml/components/RadArrMovieGridItem.qml \
    qml/components/RadArrMovieListItem.qml \
    qml/components/Radarr/MoviesPageHeader.qml \
    qml/components/Radarr/RadarrIcon.qml \
    qml/cover/CoverPage.qml \
    qml/dialogs/LogoutDialog.qml \
    qml/dialogs/RadArrMoviesSortDialog.qml \
    qml/dialogs/RadArrMoviesViewModeDialog.qml \
    qml/pages/HomePage.qml \
    qml/pages/RadArrIndexerPage.qml \
    qml/pages/RadArrIndexersPage.qml \
    qml/pages/RadArrMoviesPage.qml \
    qml/pages/RadArrLoginPage.qml \
    qml/pages/RadArrLogoutPage.qml \
    rpm/harbour-squidarr.changes.in \
    rpm/harbour-squidarr.changes.run.in \
    rpm/harbour-squidarr.spec \
    translations/*.ts \
    harbour-squidarr.desktop

SAILFISHAPP_ICONS = 86x86 108x108 128x128 172x172

# to disable building translations every time, comment out the
# following CONFIG line
CONFIG += sailfishapp_i18n

# German translation is enabled as an example. If you aren't
# planning to localize your app, remember to comment out the
# following TRANSLATIONS line. And also do not forget to
# modify the localized app name in the the .desktop file.
TRANSLATIONS += translations/harbour-squidarr-de.ts

HEADERS += \
    src/api.h \
    src/apiworker.h \
    src/app.h \
    src/commands/command.h \
    src/commands/radarrloadindexercommand.h \
    src/forms/form.h \
    src/forms/nullform.h \
    src/logger.h \
    src/models/apiinfomodel.h \
    src/models/arrtype.h \
    src/models/radarrindexer.h \
    src/models/radarrindexerfield.h \
    src/models/radarrindexerfields.h \
    src/models/radarrindexerfieldselectoption.h \
    src/models/radarrindexerfieldselectoptions.h \
    src/models/radarrindexeslistmodel.h \
    src/models/radarrindexlistitem.h \
    src/models/radarrmovieimage.h \
    src/models/radarrmovieimages.h \
    src/models/radarrmovielistitem.h \
    src/models/radarrmovieslistmodel.h \
    src/models/requestinfo.h \
    src/services/authservice.h \
    src/services/cachestorage.h \
    src/services/commandrunner.h \
    src/services/entitymanager.h \
    src/services/postercache.h \
    src/services/radarrindexerservice.h \
    src/services/radarrmovieservice.h \
    src/settings.h

RESOURCES += \
    qml.qrc
