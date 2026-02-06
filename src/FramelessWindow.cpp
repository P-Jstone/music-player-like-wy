#include "FramelessWindow.h"

FramelessWindow::FramelessWindow(QWindow *parent) : QQuickWindow{parent}
{
    this->setFlags(Qt::Window | Qt::FramelessWindowHint | Qt::WindowMinMaxButtonsHint);
}

void FramelessWindow::mousePressEvent(QMouseEvent *event)
{
    this->start_pos = event->globalPosition();
    this->window_pos = this->position();
    this->window_size = this->size();
    event->ignore();

    QQuickWindow::mousePressEvent(event);
}

void FramelessWindow::mouseReleaseEvent(QMouseEvent *event)
{
    this->window_pos = this->position();
    QQuickWindow::mouseReleaseEvent(event);
}

void FramelessWindow::mouseMoveEvent(QMouseEvent *event)
{
    QPointF pos = event->position();
    if (event->buttons() & Qt::LeftButton)
    {
        // 改变大小
        
    } else {
        mouse_pos = this->getMousePos(pos);
        this->setCursorIcon();
    }
    QQuickWindow::mouseMoveEvent(event);
}

void FramelessWindow::setWindowGeometry(const QPointF &pos)
{
    QPointF offset = pos - this->start_pos;
    QRectF geom;
    geom.setTopLeft(this->window_pos);
    geom.setSize(this->window_size);

    switch (this->mouse_pos)
    {
    case TOPLEFT:
        geom.setTopLeft(geom.topLeft() + offset);
        break;
    case TOP:
        geom.setTop(geom.top() + offset.y());
        break;
    case TOPRIGHT:
        geom.setTopRight(geom.topRight() + offset);
        break;
    case RIGHT:
        geom.setRight(geom.right() + offset.x());
        break;
    case BOTTOMRIGHT:
        geom.setBottomRight(geom.bottomRight() + offset);
        break;
    case BOTTOM:
        geom.setBottom(geom.bottom() + offset.y());
        break;
    case BOTTOMLEFT:
        geom.setBottomLeft(geom.bottomLeft() + offset);
        break;
    case LEFT:
        geom.setLeft(geom.left() + offset.x());
        break;
    default:
        break;
    }
    this->setGeometry(geom.toRect());
}

void FramelessWindow::setCursorIcon()
{
    static bool isSet = false;
    switch (this->mouse_pos)
    {
    case TOPLEFT:
    case BOTTOMRIGHT:
        this->setCursor(Qt::SizeFDiagCursor);
        isSet = true;
        break;
    case TOPRIGHT:
    case BOTTOMLEFT:
        this->setCursor(Qt::SizeBDiagCursor);
        isSet = true;
        break;
    case TOP:
    case BOTTOM:
        this->setCursor(Qt::SizeVerCursor);
        isSet = true;
        break;
    case LEFT:
    case RIGHT:
        this->setCursor(Qt::SizeHorCursor);
        isSet = true;
        break;
    default:
        if (isSet)
        {
            isSet = false;
            this->unsetCursor();
        }
        break;
    }
}

FramelessWindow::MousePosition FramelessWindow::getMousePos(const QPointF &pos)
{
    int x = pos.x();
    int y = pos.y();
    int w = this->width();
    int h = this->height();

    if (x >= 0 && x <= this->step && y >= 0 && y <= this->step)
    {
        mouse_pos = TOPLEFT;
    }
    else if (x > this->step && x < (w - this->step) && y >= 0 && y <= this->step)
    {
        mouse_pos = TOP;
    }
    else if (x >= (w - this->step) && x <= w && y >= 0 && y <= this->step)
    {
        mouse_pos = TOPRIGHT;
    }
    else if (x >= (w - this->step) && x <= w && y > this->step && y < (h - this->step))
    {
        mouse_pos = RIGHT;
    }
    else if (x >= (w - this->step) && x <= w && y >= (h - this->step) && y <= h)
    {
        mouse_pos = BOTTOMRIGHT;
    }
    else if (x > this->step && x < (w - this->step) && y >= (h - this->step) && y <= h)
    {
        mouse_pos = BOTTOM;
    }
    else if (x >= 0 && x <= this->step && y >= (h - this->step) && y <= h)
    {
        mouse_pos = BOTTOMLEFT;
    }
    else if (x >= 0 && x <= this->step && y > this->step && y < (h - this->step))
    {
        mouse_pos = LEFT;
    }
    else
    {
        mouse_pos = NORMAL;
    }
    return mouse_pos;
}
