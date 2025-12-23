#ifndef RGZ_H
#define RGZ_H

#include <QMainWindow>
#include <QTimer>
#include <QRandomGenerator> //

QT_BEGIN_NAMESPACE
namespace Ui {
class rgz;
}
QT_END_NAMESPACE

class rgz : public QMainWindow
{
    Q_OBJECT
public:
    rgz(QWidget *parent = nullptr);
    ~rgz();

public slots:
    void onTimeout();
    void updateShake();
    void makeRightBorderDiagonal(double coef);
    void startShake(int intensivity, int durartion);
private:
    Ui::rgz *ui;
    QTimer *timer;
    QSize windowSizePrev;
    QPixmap jumpSheet;
    QPixmap ActFirstSheet;
    QPixmap ActSecondSheet;
    QPixmap ActThirdSheet;
    int currentFrame;
    int ActionNumber;
    int loopCount;

    bool isShaking;
    QPoint shakeOriginalPos;
    int shakeIntensity;
    int shakeCounter;
    int shakeDuration;
    double coef;
};
#endif // RGZ_H
