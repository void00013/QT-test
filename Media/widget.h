#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QCamera>
#include <QMediaCaptureSession>
#include <QVideoWidget>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;

private slots:
    void startCamera();
    void stopCamera();
    void playAudio();
    void onCameraDeviceChanged(int index);

private:
    QVideoWidget *videoWidget;
    QCamera *camera;
    QMediaCaptureSession captureSession;

    QMediaPlayer *audioPlayer;
    QAudioOutput *audioOutput;

    QComboBox *cameraSelector;
    QPushButton *startBtn;
    QPushButton *stopBtn;
    QPushButton *playAudioBtn;
    QLabel *statusLabel;
};
#endif // WIDGET_H
