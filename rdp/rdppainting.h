/*
 * SPDX-FileCopyrightText: 2026 KRDC-M contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

#include <QElapsedTimer>
#include <QImage>
#include <QPainter>

#include "krdc_debug.h"

// Draws the part remoteRect of the desktop over target. A server may not give
// the size that was asked for: what the image lacks stays black, so that the
// rest is where updates and pointer input expect it.
// Scales directly into the backing store. Setting DPR on a shared QImage or
// calling image.scaled() would allocate another full frame per paint.
inline void paintRemoteRect(QPainter &painter, const QSizeF &target, const QImage &image, const QRect &remoteRect)
{
    const QRect available = remoteRect.intersected(image.rect());
    if (available != remoteRect) {
        painter.fillRect(QRectF(QPointF(), target), Qt::black);
    }
    if (available.isEmpty()) {
        return;
    }
    const qreal sx = target.width() / remoteRect.width();
    const qreal sy = target.height() / remoteRect.height();
    const QPointF offset = available.topLeft() - remoteRect.topLeft();
    painter.drawImage(QRectF(offset.x() * sx, offset.y() * sy, available.width() * sx, available.height() * sy), image, available);
}

// Reports the painting of one window to the log every five seconds.
class RdpRenderStatistics
{
public:
    void begin()
    {
        if (!m_period.isValid()) {
            m_period.start();
        }
        m_paint.start();
    }

    void end(const QSize &source, const QSizeF &target, const QPaintDevice *window)
    {
        m_nanoseconds += m_paint.nsecsElapsed();
        ++m_frames;
        if (m_period.elapsed() < 5000) {
            return;
        }
        qCInfo(KRDC) << "Render stats: paint FPS" << m_frames * 1000.0 / m_period.elapsed() << "mean paint ms" << m_nanoseconds / 1000000.0 / m_frames
                     << "source" << source << "target" << target << "DPR" << window->devicePixelRatio();
        m_period.restart();
        m_frames = 0;
        m_nanoseconds = 0;
    }

private:
    QElapsedTimer m_period;
    QElapsedTimer m_paint;
    quint64 m_frames = 0;
    qint64 m_nanoseconds = 0;
};
