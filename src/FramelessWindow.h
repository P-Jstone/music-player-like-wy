#pragma once

#include <QQuickWindow>

class FramelessWindow : public QQuickWindow
{
    Q_OBJECT

    enum MousePosition
    {
        TOPLEFT = 1,
        TOP,
        TOPRIGHT,
        RIGHT,
        BOTTOMRIGHT,
        BOTTOM,
        BOTTOMLEFT,
        LEFT,
        NORMAL
    };

  public:
    explicit FramelessWindow(QWindow *parent = nullptr);

  protected:
    void mousePressEvent(QMouseEvent *evnent) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

  private:
    void setWindowGeometry(const QPointF &pos);
    void setCursorIcon();
    MousePosition getMousePos(const QPointF &pos);
    // 缩放边界
    int step = 8;
    // 鼠标大概位置
    MousePosition mouse_pos = NORMAL;
    // 窗口基于鼠标的起始位置
    QPointF start_pos;
    // 窗口基于桌面的位置
    QPointF window_pos;
    // 保存窗口原大小
    QSize window_size;
};
