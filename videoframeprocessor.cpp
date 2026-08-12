#include "videoframeprocessor.h"

// Qt6 migration:
//   Replaced the QAbstractVideoSurface::present() pull model with the QVideoSink
//   push model. QVideoFrame::toImage() handles pixel-format conversion, so the
//   large manual supportedPixelFormats()/isFormatSupported() tables from the Qt5
//   implementation are no longer required.

VideoFrameProcessor::VideoFrameProcessor(QObject *parent) : QObject(parent)
{
    hasFrame = false;
    connect(&m_sink, &QVideoSink::videoFrameChanged,
            this, &VideoFrameProcessor::OnVideoFrameChanged);
}

VideoFrameProcessor::~VideoFrameProcessor()
{

}

void VideoFrameProcessor::OnVideoFrameChanged(const QVideoFrame &frame)
{
    if (frame.isValid())
    {
        // QVideoFrame::toImage() performs the map + pixel-format conversion that
        // was previously done by hand via QVideoFrame::map()/imageFromPixelFormat.
        QImage image = frame.toImage();
        if (!image.isNull())
        {
            if (!hasFrame)
            {
                mediaResolution = frame.size();
                hasFrame = true;
                emit medialLoaded();
            }
            emit newFrame(image);
        }
    }
}
