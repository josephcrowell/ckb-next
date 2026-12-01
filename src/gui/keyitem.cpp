#include "keyitem.h"
#include <QPainter>
#include "kblight.h"
#include "lightcontroller.h"

KeyItem::KeyItem(QQuickItem* parent) : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
    setAcceptedMouseButtons(Qt::LeftButton);
    setAcceptHoverEvents(true);
    renderer.setSize(size());
}

void KeyItem::paint(QPainter* painter){
    // Nothing to draw while the size is too small; the fill colour stays transparent
    if(!renderer.canPaint())
        return;
    renderer.paint(painter);
}

void KeyItem::setLight(LightController* light){
    if(_light == light)
        return;
    if(_light)
        disconnect(_light, nullptr, this, nullptr);
    _light = light;
    if(_light){
        connect(_light, &LightController::lightChanged, this, &KeyItem::lightSwitched);
        connect(_light, &LightController::lightUpdated, this, &KeyItem::loadLight);
        connect(_light, &LightController::colorsChanged, this, [this](){
            if(_light && _light->light())
                setColorMap(_light->light()->colorMap());
        });
        // ColorMap isn't a QML type, so the preview is connected here
        connect(_light, &LightController::previewFrame, this, &KeyItem::displayColorMap);
        lightSwitched();
    }
    emit lightChanged();
}

void KeyItem::lightSwitched(){
    clearSelection();
    clearAnimation();
    loadLight();
}

void KeyItem::loadLight(){
    if(!_light || !_light->light())
        return;
    KbLight* light = _light->light();
    setMap(light->map());
    setColorMap(light->colorMap());
}

void KeyItem::setRgbMode(bool rgbMode){
    if(renderer.rgbMode() == rgbMode)
        return;
    renderer.setRgbMode(rgbMode);
    update();
    emit rgbModeChanged();
}

void KeyItem::setMonochrome(bool monochrome){
    if(renderer.monochrome() == monochrome)
        return;
    renderer.setMonochrome(monochrome);
    update();
    emit monochromeChanged();
}

void KeyItem::setMap(const KeyMap& map){
    renderer.setMap(map);
    update();
    emit mapChanged();
}

void KeyItem::setColorMap(const QColorMap& colorMap){
    renderer.setColorMap(colorMap);
    update();
}

void KeyItem::setBindMap(const KeyRenderer::BindMap& bindMap){
    renderer.setBindMap(bindMap);
    update();
}

void KeyItem::displayColorMap(const ColorMap& newDisplayMap, const QSet<QString>& indicators, quint64 renderInterval){
    Q_UNUSED(renderInterval);
    if(!isVisible())
        return;
    renderer.setDisplayColorMap(newDisplayMap, indicators);
    update();
}

void KeyItem::setSelection(const QStringList& keys){
    renderer.setSelection(keys);
    update();
    emit selectionChanged(keys);
}

void KeyItem::selectAll(){
    const QStringList selected = renderer.selectAll();
    update();
    emit selectionChanged(selected);
}

void KeyItem::clearSelection(){
    renderer.clearSelection();
    update();
    emit selectionChanged(QStringList());
}

void KeyItem::setAnimation(const QStringList& keys){
    renderer.setAnimation(keys);
    update();
}

void KeyItem::setAnimationToSelection(){
    renderer.setAnimationToSelection();
    update();
}

void KeyItem::clearAnimation(){
    renderer.clearAnimation();
    update();
}

void KeyItem::geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry){
    QQuickPaintedItem::geometryChange(newGeometry, oldGeometry);
    if(newGeometry.size() != oldGeometry.size()){
        renderer.setSize(newGeometry.size());
        update();
    }
}

void KeyItem::mousePressEvent(QMouseEvent* event){
    event->accept();
    switch(renderer.press(event->position(), event->modifiers())){
    case KeyRenderer::PRESS_SIDELIGHT_TOGGLED:
        emit sidelightToggled();
        update();
        break;
    case KeyRenderer::PRESS_M95_LIGHT_TOGGLED:
        emit m95LightToggled();
        update();
        break;
    case KeyRenderer::PRESS_SELECTED:
        update();
        break;
    case KeyRenderer::PRESS_MISSED:
        break;
    }
}

void KeyItem::mouseMoveEvent(QMouseEvent* event){
    event->accept();
    if(renderer.move(event->position()))
        update();
}

void KeyItem::mouseReleaseEvent(QMouseEvent* event){
    event->accept();
    QStringList selected;
    if(!renderer.release(selected))
        return;
    update();
    emit selectionChanged(selected);
}

void KeyItem::hoverMoveEvent(QHoverEvent* event){
    setHoveredKeyName(renderer.keyNameAt(event->position()));
}

void KeyItem::hoverLeaveEvent(QHoverEvent* event){
    Q_UNUSED(event);
    setHoveredKeyName(QString());
}

void KeyItem::setHoveredKeyName(const QString& name){
    if(_hoveredKeyName == name)
        return;
    _hoveredKeyName = name;
    emit hoveredKeyNameChanged();
}
