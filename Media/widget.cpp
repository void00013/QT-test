#include "widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaDevices>
#include <QFileDialog>
#include <QCameraDevice>
#include <QMessageBox>
#include <QAudioDevice>
#include <QCoreApplication>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Qt6 Multimedia Test - GStreamer Backend Check");
    resize(800, 600);

    // Main Layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Video Output Widget
    videoWidget = new QVideoWidget(this);
    videoWidget->setMinimumSize(640, 480);
    mainLayout->addWidget(videoWidget);

    // Controls Layout
    QHBoxLayout *controlsLayout = new QHBoxLayout();
    
    // Camera Selection
    cameraSelector = new QComboBox(this);
    const QList<QCameraDevice> cameras = QMediaDevices::videoInputs();
    for (const QCameraDevice &cameraDevice : cameras) {
        cameraSelector->addItem(cameraDevice.description(), QVariant::fromValue(cameraDevice.id()));
    }
    controlsLayout->addWidget(cameraSelector);

    // Buttons
    startBtn = new QPushButton("Start Camera", this);
    stopBtn = new QPushButton("Stop Camera", this);
    playAudioBtn = new QPushButton("Play Audio...", this);
    
    controlsLayout->addWidget(startBtn);
    controlsLayout->addWidget(stopBtn);
    controlsLayout->addWidget(playAudioBtn);

    mainLayout->addLayout(controlsLayout);

    // Status Label for Backend check
    statusLabel = new QLabel(this);
    QString backend = qEnvironmentVariable("QT_MEDIA_BACKEND");
    if (backend.isEmpty()) {
        backend = "Not Set (using Qt default: gstreamer, ffmpeg or native)";
    }
    statusLabel->setText(QString("<b>QT_MEDIA_BACKEND:</b> %1").arg(backend));
    statusLabel->setStyleSheet("color: blue;");
    mainLayout->addWidget(statusLabel);

    // Setup Camera & Media
    camera = new QCamera(this);
    captureSession.setCamera(camera);
    captureSession.setVideoOutput(videoWidget);

    audioPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    audioPlayer->setAudioOutput(audioOutput);

    // Connections
    connect(startBtn, &QPushButton::clicked, this, &Widget::startCamera);
    connect(stopBtn, &QPushButton::clicked, this, &Widget::stopCamera);
    connect(playAudioBtn, &QPushButton::clicked, this, &Widget::playAudio);
    connect(cameraSelector, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &Widget::onCameraDeviceChanged);

    // Error handling
    connect(camera, &QCamera::errorOccurred, this, [this](QCamera::Error error, const QString &errorString) {
        QMessageBox::critical(this, "Camera Error", errorString);
    });

    connect(audioPlayer, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error error, const QString &errorString) {
        QMessageBox::critical(this, "Audio Error", errorString);
    });

    // Initialize with first camera
    if (!cameras.isEmpty()) {
        onCameraDeviceChanged(0);
    }
}

Widget::~Widget()
{
    if (camera->isActive()) {
        camera->stop();
    }
}

void Widget::startCamera()
{
    camera->start();
    statusLabel->setText("Camera Started. <b>QT_MEDIA_BACKEND:</b> " + qEnvironmentVariable("QT_MEDIA_BACKEND"));
}

void Widget::stopCamera()
{
    camera->stop();
    statusLabel->setText("Camera Stopped. <b>QT_MEDIA_BACKEND:</b> " + qEnvironmentVariable("QT_MEDIA_BACKEND"));
}

void Widget::playAudio()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Select Audio File", "", "Audio Files (*.mp3 *.wav *.ogg *.m4a *.flac)");
    if (!fileName.isEmpty()) {
        audioPlayer->setSource(QUrl::fromLocalFile(fileName));
        audioOutput->setVolume(1.0);
        audioPlayer->play();
        statusLabel->setText("Playing Audio: " + fileName);
    }
}

void Widget::onCameraDeviceChanged(int index)
{
    const QList<QCameraDevice> cameras = QMediaDevices::videoInputs();
    if (index >= 0 && index < cameras.size()) {
        camera->setCameraDevice(cameras.at(index));
    }
}
