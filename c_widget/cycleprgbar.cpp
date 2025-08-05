#include "cycleprgbar.h"
#include "ui_cycleprgbar.h"
#include <QPainter>

CyclePrgbar::CyclePrgbar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CyclePrgbar),
    _lineW(20),_startAngle(0),_lenAngel(360),
    _rotete(ROTATE_CLOCKWISE),
    _min(0),_max(100),_val(0)
{
    ui->setupUi(this);
}

CyclePrgbar::~CyclePrgbar()
{
    delete ui;
}

void CyclePrgbar::setSize(int size)
{
    setSize(size, size);
}

void CyclePrgbar::setSize(int w, int h)
{
    setMinimumSize(w, h);
    setMaximumSize(w, h);
}

void CyclePrgbar::setLineWidth(int w)
{
    _lineW = w;
}

void CyclePrgbar::setRotateRange(int start, int len, ROTATE_ORIENTATION rotate)
{
    if (start<-360 || start>360 || len<0 || len>360)
        return ;
    _startAngle = start;
    _lenAngel = len;
    _rotete = rotate;
}

void CyclePrgbar::addColor(qreal pos, const QColor &color)
{
    if (pos<0 || pos>1)
        return ;
    _color[pos] = color;
}

void CyclePrgbar::setRange(int min, int max)
{
    if (min>=max)
        return ;
    _min = min;
    _max = max;
}

void CyclePrgbar::setValue(int val)
{
    if (_val==val)
        return ;
    if (val<_min || val>_max)
        return ;
    // 数值转换成角度
    // 0 ~ 100
    // _var = 240*val/100
    _val = _lenAngel*(val-_min)/(_max-_min);
    update();
}

void CyclePrgbar::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    // 获取画布矩形
    const QRect& area = this->rect();
    // 画圆矩形
    const QRect& area_draw = area.adjusted(_lineW/2, _lineW/2, -(_lineW/2), -(_lineW/2));
    // 圆心
    const QPoint& cycle_point = area.center();
    // 先画一个底
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(Qt::gray);
    pen.setCapStyle(Qt::RoundCap);
    pen.setWidth(_lineW);
    painter.setPen(pen);
    if (ROTATE_CLOCKWISE==_rotete)
        painter.drawArc(area_draw, _startAngle*16, _lenAngel*16);
    else
        painter.drawArc(area_draw, _startAngle*16, -(_lenAngel*16));
    //painter.drawArc(area_draw, 225*16, -270*16);
    //
    // 画显示部分
    int size = _color.size();
    const QList<qreal>& c_keys = _color.keys();
    const QList<QColor>& c_vals = _color.values();
    if (size>1) {
        //QLinearGradient lineGradient(0,0,width(),height());
        int startColor;
        if (ROTATE_CLOCKWISE==_rotete)
            startColor = _startAngle;
        else
            startColor = _startAngle-_lenAngel;
        QConicalGradient conicalGradient(cycle_point, startColor);
#if 0
        // -30 ~ 210
        // 0 ~ 240 1/8=0.125
        conicalGradient.setColorAt(0.0,QColor(230,77,39));
        conicalGradient.setColorAt(0.125*1,QColor(235,133,56)); // 0
        conicalGradient.setColorAt(0.125*2,QColor(211,187,69));
        conicalGradient.setColorAt(0.125*3,QColor(113,227,89)); // 90

        conicalGradient.setColorAt(0.125*4,QColor(12,252,106));
        conicalGradient.setColorAt(0.125*5,QColor(0,245,183));  // 180
        conicalGradient.setColorAt(0.125*6,QColor(0,235,253));
        //
        conicalGradient.setColorAt(0.125*7,Qt::gray);
        conicalGradient.setColorAt(1,QColor(230,77,39));
#else
        for (int i=0;i<size;i++) {
            conicalGradient.setColorAt(c_keys.at(i), c_vals.at(i));
        }
        QBrush brush(conicalGradient);
        pen.setBrush(brush);
#endif
    } else if (1==size) {
        // 设置单颜色
        pen.setColor(c_vals.at(0));
    } else {
        // 设置默认颜色
        pen.setColor(Qt::green);
    }
    //
    painter.setPen(pen);
    // 210 ~ -30
    // 0 ~ 240
    if (ROTATE_CLOCKWISE==_rotete)
        painter.drawArc(area_draw, _startAngle*16, _val*16);
    else
        painter.drawArc(area_draw, _startAngle*16, -(_val*16));
    //painter.drawArc(area_draw, 225*16, -(_val*16));
    // 在终点位置画一个园
    pen.setWidth(_lineW/2);
    pen.setColor(Qt::white);
    painter.setPen(pen);
    if (ROTATE_CLOCKWISE==_rotete)
        painter.drawArc(area_draw, (_startAngle+_val)*16, 1);
    else
        painter.drawArc(area_draw, (_startAngle-_val)*16, 1);

}
