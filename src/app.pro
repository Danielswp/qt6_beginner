TEMPLATE = subdirs

SUBDIRS += \
    appcore \
    appcast \
    appgui \
    appthread \



appcore.depends = 
appcast.depends = appcore
appgui.depends = appcore
appthread.depends = appcore

