#include "videolabel.h"

#include <QUrl>
//#include <QCoreApplication>
//#include <QThread>

VideoLabel::VideoLabel(QString path, QString filename, QWidget *parent) : QLabel(parent)
{
    m_path = path;
    m_filename = filename;
    setScaledContents(true);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    resolution_set = false;
    m_medialLoaded = false;

    // Qt6 migration:
    //   - QMediaPlaylist removed  -> loop with QMediaPlayer::setLoops(Infinite)
    //   - setMedia(QUrl)          -> setSource(QUrl)
    //   - setVideoOutput(surface) -> setVideoSink(QVideoSink*) driven by VideoFrameProcessor
    mediaPlayer.setSource(QUrl::fromLocalFile(m_path + m_filename));
    mediaPlayer.setVideoSink(vfp.videoSink());
    mediaPlayer.setLoops(QMediaPlayer::Infinite);
    connect(&vfp, SIGNAL(newFrame(QImage)), this, SLOT(OnNewFrame(QImage)));
    m_videoError = false;
    mediaPlayer.play();
}

VideoLabel::~VideoLabel()
{

}

bool VideoLabel::videoError()
{
    // Qt6: QAbstractVideoSurface (and its error enum) was removed; rely on
    // QMediaPlayer error reporting only.
    if(mediaPlayer.error() != QMediaPlayer::FormatError)
        return false;
    else
        return true;
}

void VideoLabel::OnNewFrame(QImage newVideoFrame)
{
    if(mutex.tryLock())
    {
        setPixmap(QPixmap::fromImage(newVideoFrame));
        if(!m_medialLoaded)
        {
            m_medialLoaded = true;
            emit medialLoaded();
        }
        mutex.unlock();
    }
}
