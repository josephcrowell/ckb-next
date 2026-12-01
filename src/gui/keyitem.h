#ifndef KEYITEM_H
#define KEYITEM_H

#include <QPointer>
#include <QQuickPaintedItem>
#include <QtQml/qqmlregistration.h>
#include "keyrenderer.h"

class LightController;

// Qt Quick UI for KeyRenderer, as KeyWidget is for Qt Widgets: paints the keys, selects them with
// the mouse and names the key under the pointer. With a light set, it shows that light's keys
// and colours and its animated preview.
class KeyItem : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(LightController* light READ light WRITE setLight NOTIFY lightChanged)
    Q_PROPERTY(bool rgbMode READ rgbMode WRITE setRgbMode NOTIFY rgbModeChanged)
    Q_PROPERTY(bool monochrome READ monochrome WRITE setMonochrome NOTIFY monochromeChanged)
    // Width over height of the key map, for layouts that keep it
    Q_PROPERTY(qreal aspectRatio READ aspectRatio NOTIFY mapChanged)
    // Friendly name of the key under the pointer, or empty (the tool tip text)
    Q_PROPERTY(QString hoveredKeyName READ hoveredKeyName NOTIFY hoveredKeyNameChanged)
public:
    explicit KeyItem(QQuickItem* parent = nullptr);

    // Reads only the renderer's data: it may run on the render thread
    void paint(QPainter* painter) override;

    inline LightController* light() const { return _light; }
    void setLight(LightController* light);
    inline bool rgbMode() const { return renderer.rgbMode(); }
    void setRgbMode(bool rgbMode);
    inline bool monochrome() const { return renderer.monochrome(); }
    void setMonochrome(bool monochrome);
    inline qreal aspectRatio() const { return renderer.aspectRatio(); }
    inline QString hoveredKeyName() const { return _hoveredKeyName; }

    // Key map, colours and bindings (types QML doesn't know; a set light provides the first two)
    void setMap(const KeyMap& map);
    void setColorMap(const QColorMap& colorMap);
    void setBindMap(const KeyRenderer::BindMap& bindMap);

    // Selection (highlighted in blue); each emits selectionChanged()
    Q_INVOKABLE void setSelection(const QStringList& keys);
    Q_INVOKABLE void selectAll();
    Q_INVOKABLE void clearSelection();
    // Animated keys (highlighted in green)
    Q_INVOKABLE void setAnimation(const QStringList& keys);
    Q_INVOKABLE void setAnimationToSelection();
    Q_INVOKABLE void clearAnimation();

public slots:
    // Colours shown instead of the colour map (an empty map clears them), as
    // KeyWidget::displayColorMap; LightController::previewFrame connects here
    void displayColorMap(const ColorMap& newDisplayMap, const QSet<QString>& indicators, quint64 renderInterval);

signals:
    void selectionChanged(const QStringList& selected);
    void sidelightToggled();
    void m95LightToggled();
    void lightChanged();
    void rgbModeChanged();
    void monochromeChanged();
    void mapChanged();
    void hoveredKeyNameChanged();

protected:
    void geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void hoverMoveEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;

private:
    // The light switched (a mode change): as KbLightWidget::setLight
    void lightSwitched();
    // Keys and colours from the light
    void loadLight();
    void setHoveredKeyName(const QString& name);

    KeyRenderer renderer;
    QPointer<LightController> _light;
    QString _hoveredKeyName;
};

#endif // KEYITEM_H
