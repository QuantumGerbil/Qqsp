#ifndef VIDEOFRAMEPROCESSOR_H
#define VIDEOFRAMEPROCESSOR_H

// Qt6 migration:
//   The Qt5 video pipeline based on QAbstractVideoSurface was removed in Qt6.
//   In Qt6 frames are delivered through QVideoSink::videoFrameChanged(QVideoFrame).
//   This class now owns a QVideoSink and re-emits decoded frames as QImage,
//   preserving the original public contract (newFrame(QImage), mediaResolution,
//   hasFrame) used by VideoLabel.
// REWRITE: In the Rust port this maps to a video-sink callback (e.g. a channel of
//          decoded frames). Ownership of QVideoSink here is Qt parent-based; the
//          Rust equivalent should model a single owner + observers explicitly.

#include <QObject>
#include <QVideoSink>
#include <QVideoFrame>
#include <QSize>
#include <QImage>

class VideoFrameProcessor : public QObject
{
    Q_OBJECT

signals:
    void medialLoaded();
    void newFrame(QImage);

public:
    explicit VideoFrameProcessor(QObject *parent = nullptr);
    ~VideoFrameProcessor();

    // The sink to hand to QMediaPlayer::setVideoSink()/setVideoOutput().
    QVideoSink *videoSink() { return &m_sink; }

    QSize mediaResolution;
    bool hasFrame;

private:
    QVideoSink m_sink;

private slots:
    void OnVideoFrameChanged(const QVideoFrame &frame);
};

#endif // VIDEOFRAMEPROCESSOR_H
