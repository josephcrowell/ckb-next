#ifndef QMLFOREIGNTYPES_H
#define QMLFOREIGNTYPES_H

#include <QtQml/qqmlregistration.h>
#include "devicecontroller.h"
#include "eventmanagercontroller.h"
#include "kbwindowinfo.h"
#include "kbwindowinfomodel.h"
#include "lightcontroller.h"
#include "updatercontroller.h"

// C++ types for QML that are also compiled without the QML UI, so they are registered here
// instead of in their own headers.

struct DeviceControllerForeign
{
    Q_GADGET
    QML_FOREIGN(DeviceController)
    QML_NAMED_ELEMENT(DeviceController)
    QML_UNCREATABLE("Created by DeviceListModel")
};

// Created by the event manager window, which edits the current mode's rules through it
struct EventManagerControllerForeign
{
    Q_GADGET
    QML_FOREIGN(EventManagerController)
    QML_NAMED_ELEMENT(EventManagerController)
};

// Passed from DeviceController to EventManagerController, and its model to the view
struct KbWindowInfoForeign
{
    Q_GADGET
    QML_FOREIGN(KbWindowInfo)
    QML_ANONYMOUS
};

struct KbWindowInfoModelForeign
{
    Q_GADGET
    QML_FOREIGN(KbWindowInfoModel)
    QML_ANONYMOUS
};

// DeviceController's light, read by the lighting page
struct LightControllerForeign
{
    Q_GADGET
    QML_FOREIGN(LightController)
    QML_NAMED_ELEMENT(LightController)
    QML_UNCREATABLE("Created by DeviceController")
};

// Created by the updater window, which sets the version
struct UpdaterControllerForeign
{
    Q_GADGET
    QML_FOREIGN(UpdaterController)
    QML_NAMED_ELEMENT(UpdaterController)
};

#endif // QMLFOREIGNTYPES_H
