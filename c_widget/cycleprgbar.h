#ifndef CYCLEPRGBAR_H
#define CYCLEPRGBAR_H

#include <QWidget>
#include <QMap>

namespace Ui {
class CyclePrgbar;
}

typedef enum {
    ROTATE_CLOCKWISE = 0,   // 顺时针
    ROTATE_ANTICLOCKWISE,   // 逆时针
} ROTATE_ORIENTATION;   // 旋转方向

class CyclePrgbar : public QWidget
{
    Q_OBJECT

public:
    explicit CyclePrgbar(QWidget *parent = 0);
    ~CyclePrgbar();
    // 外形参数设置
    void setSize(int size);     // 设置控件大小
    void setSize(int w, int h);
    void setLineWidth(int w);   // 设置进度条宽度
    // 设置旋转范围,东边为0度
    void setRotateRange(int start, int len, ROTATE_ORIENTATION rotate);
    // 设置渐变色，如果有的话，这里设置8个卯点，从起点开始顺时针每隔45度设置一个
    void addColor(qreal pos, const QColor& color);
    // 设置最大最小值
    void setRange(int min, int max);

public slots:
    void setValue(int val);

protected:
    void paintEvent(QPaintEvent *event);

private:
    Ui::CyclePrgbar *ui;
    //
    int _lineW;         // 进度条宽度
    int _startAngle;    // 起始角度 0~360
    int _lenAngel;      // 弧长度  0~360
    ROTATE_ORIENTATION _rotete; // 旋转方向
    QMap<qreal, QColor> _color;
    // 数值范围和当前值
    int _min, _max;
    int _val;   // 当前值，弧度
    //

};

#endif // CYCLEPRGBAR_H
