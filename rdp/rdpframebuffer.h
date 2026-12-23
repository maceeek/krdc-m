/*
 * SPDX-FileCopyrightText: 2026 KRDC-M contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

#include <QImage>
#include <QRect>
#include <atomic>
#include <cstring>
#include <mutex>
#include <span>
#include <utility>

// GDI keeps a raw pointer into its working image. Publish an owned copy only
// after EndPaint; QImage's implicit sharing cannot protect writes through that
// raw pointer. The GUI retains an immutable snapshot, including across resize.
class RdpFrameBuffer
{
public:
    void publish(const QImage &image)
    {
        auto completed = image.copy();
        std::lock_guard lock(m_mutex);
        m_image = std::move(completed);
    }

    // The same when only parts of the image changed since it was published. A
    // session across several monitors has a surface for each of them, and every
    // surface ends its own paint: copying all monitors each time adds up.
    void publish(const QImage &image, std::span<const QRect> changes)
    {
        Q_ASSERT(image.depth() == 32);
        {
            std::lock_guard lock(m_mutex);
            // snapshot() waits for the lock, so when nobody shares the image now,
            // nobody reads it while it is written.
            if (m_image.size() == image.size() && m_image.format() == image.format() && m_image.isDetached()) {
                std::atomic_thread_fence(std::memory_order_acquire);
                for (const QRect &change : changes) {
                    const QRect rect = change.intersected(image.rect());
                    for (int y = rect.top(); y <= rect.bottom(); ++y) {
                        std::memcpy(m_image.scanLine(y) + rect.left() * 4, image.constScanLine(y) + rect.left() * 4, rect.width() * 4);
                    }
                }
                return;
            }
        }
        publish(image);
    }

    QImage snapshot() const
    {
        std::lock_guard lock(m_mutex);
        return m_image;
    }

private:
    mutable std::mutex m_mutex;
    QImage m_image;
};
