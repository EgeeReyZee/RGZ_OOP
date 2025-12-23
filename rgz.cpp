#include "rgz.h"
#include "ui_rgz.h"
#include <QDebug>

int k = 1;

rgz::rgz(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::rgz)
    , timer(nullptr)
    , currentFrame(0)
    , ActionNumber(1)
    , loopCount(0)
    , isShaking(false)
    , shakeIntensity(0)
    , shakeCounter(0)
    , shakeDuration(0)
    , coef(0.0)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);

    jumpSheet.load("C:/Users/EgeeReyZee/Documents/RGZ/res/JumpSheet.png");
    ActFirstSheet.load("C:/Users/EgeeReyZee/Documents/RGZ/res/ActFirstSheet.png");
    ActSecondSheet.load("C:/Users/EgeeReyZee/Documents/RGZ/res/ActSecondSheet.png");
    ActThirdSheet.load("C:/Users/EgeeReyZee/Documents/RGZ/res/ActThirdSheet.png");
    QPixmap TBL("C:/Users/EgeeReyZee/Documents/RGZ/res/TopBorderLeft.jpg");
    QPixmap TBM("C:/Users/EgeeReyZee/Documents/RGZ/res/TopBorderMiddle.jpg");
    QPixmap TBR("C:/Users/EgeeReyZee/Documents/RGZ/res/TopBorderRight.jpg");

    ui->TopBorderRight->setPixmap(TBR);
    ui->TopBorderMiddle->setPixmap(TBM);
    ui->TopBorderMiddle->setScaledContents(true);
    ui->TopBorderLeft->setPixmap(TBL);
    QPixmap frame = ActFirstSheet.copy(0, 0, 128, 128);
    ui->stickman->setPixmap(frame);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &rgz::onTimeout);
    timer->start(32);

    windowSizePrev = this->size();

    ui->stickman->setGeometry(40, windowSizePrev.height() - 153, 128, 128);
    ui->RightBorder->setGeometry(windowSizePrev.width() - 5, 20, 5, windowSizePrev.height());
    ui->LeftBorder->setGeometry(0, 20, 5, windowSizePrev.height());
    ui->BottomBorder->setGeometry(0, windowSizePrev.height() - 25, windowSizePrev.width(), 5);
    ui->bgrnd->setGeometry(0, 0, windowSizePrev.width(), windowSizePrev.height() - 25);

    QTimer *shakeTimer = new QTimer(this);
    connect(shakeTimer, &QTimer::timeout, this, &rgz::updateShake);
    shakeTimer->start(32);
}

void rgz::startShake(int intensity = 15, int durationMs = 400)
{
    isShaking = true;
    shakeOriginalPos = pos();
    shakeIntensity = intensity;
    shakeCounter = 0;
    shakeDuration = durationMs / 32;
}

void rgz::updateShake()
{
    if(!isShaking) return;

    if(shakeCounter >= shakeDuration) {
        move(shakeOriginalPos);
        isShaking = false;
        return;
    }

    int dx = QRandomGenerator::global()->bounded(-shakeIntensity, shakeIntensity + 1);
    int dy = QRandomGenerator::global()->bounded(-shakeIntensity, shakeIntensity + 1);

    move(shakeOriginalPos.x() + dx, shakeOriginalPos.y() + dy);
    shakeCounter++;
}

void rgz::makeRightBorderDiagonal(double coeffi)
{
    coef = coeffi;
    int borderWidth = 5;
    int borderHeight = height() - 40;

    QPolygon polygon;
    polygon << QPoint(0, 0)
            << QPoint(borderWidth, 0)
            << QPoint(borderWidth, borderHeight)
            << QPoint(0, borderHeight * coef);

    QRegion region(polygon);
    ui->RightBorder->setMask(region);

    ui->RightBorder->setGeometry(
        width() - borderWidth,
        20,
        borderWidth,
        borderHeight
        );
}

void rgz::onTimeout()
{
    QRect stickmanCurrentGeometry = ui->stickman->geometry();
    QSize windowSize = this->size();

    if (windowSizePrev != windowSize) {
        ui->TopBorderRight->setGeometry(windowSize.width() - 121, 0, 121, 20);
        ui->TopBorderMiddle->setGeometry(51, 0, windowSize.width() - 119, 20);
        ui->RightBorder->setGeometry(windowSize.width() - 5, 20, 5, windowSize.height());
        ui->LeftBorder->setGeometry(0, 20, 5, windowSize.height());
        ui->BottomBorder->setGeometry(0, windowSize.height() - 25, windowSize.width(), 5);
        windowSizePrev = windowSize;
    }
    if (ActionNumber == 1) {
        if (currentFrame < 40) {
            currentFrame++;
        }
        else {
            ActionNumber++;
            currentFrame = 0;
        }
    }
    else if (ActionNumber == 2) {
        if (currentFrame < 141 * 2) {
            int frameX = currentFrame / 2 * 128;
            QPixmap frame = ActFirstSheet.copy(frameX, 0, 128, 128);
            ui->stickman->setPixmap(frame);
            currentFrame++;
        }
        else {
            ActionNumber++;
            currentFrame = 0;
        }
    }
    else if (ActionNumber == 3) {
        if ((currentFrame >= 15 && k == 1) || (currentFrame <= 0 && k == -1))
            k *= -1;
        int frameX = currentFrame * 128;
        QPixmap frame = jumpSheet.copy(frameX, 0, 128, 128);
        ui->stickman->setPixmap(frame);
        currentFrame += k;
        if (currentFrame == 0 && k == -1) {
            resize(windowSize.width(), windowSize.height() + 10);
            ui->stickman->setGeometry(stickmanCurrentGeometry.x(), stickmanCurrentGeometry.y() + 10, 128, 128);
            startShake(3, 300);
            ui->bgrnd->setGeometry(0, 80*(loopCount / 30), windowSize.width(), windowSize.height() - 80*(loopCount / 30));
        }
        loopCount++;
        if (loopCount == 16*2*6) {
            delete ui->bgrnd;
            ActionNumber++;
            currentFrame = 0;
        }
    }
    else if (ActionNumber == 4) {
        if (currentFrame < 50 * 2) {
            int frameX = currentFrame / 2 * 128;
            QPixmap frame = ActSecondSheet.copy(frameX, 0, 128, 128);
            ui->stickman->setPixmap(frame);
            ui->stickman->setGeometry(stickmanCurrentGeometry.x() + currentFrame/30,
                                      stickmanCurrentGeometry.y(),
                                      128, 128);
            currentFrame++;
        }
        else {
            ActionNumber++;
            currentFrame = 0;
            ui->stickman->setGeometry(windowSize.width() - 128,
                                      stickmanCurrentGeometry.y(),
                                      128, 128);
        }
    }
    else if (ActionNumber == 5) {
        if (currentFrame < 52 * 2) {
            int frameX = currentFrame / 2 * 128;
            QPixmap frame = ActThirdSheet.copy(frameX, 0, 128, 128);
            ui->stickman->setPixmap(frame);
            currentFrame++;
            makeRightBorderDiagonal(1.0 / currentFrame);
        }
        else {
            ActionNumber++;
            currentFrame = 0;
        }
    }
    else if (ActionNumber == 6) {
        if (currentFrame < 50 * 2) {
            int frameX = currentFrame / 2 * 128;
            QPixmap frame = ActSecondSheet.copy(frameX, 0, 128, 128);
            ui->stickman->setPixmap(frame);
            ui->stickman->setGeometry(stickmanCurrentGeometry.x() + currentFrame/5,
                                      stickmanCurrentGeometry.y(),
                                      128, 128);
            currentFrame++;
        }
        else {
            ActionNumber++;
            currentFrame = 0;
        }
    }
}

rgz::~rgz()
{
    if(timer && timer->isActive()) {
        timer->stop();
    }
    delete ui;
}
