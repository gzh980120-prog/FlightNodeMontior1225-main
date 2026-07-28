#ifndef VIEWLINKKEY_H
#define VIEWLINKKEY_H

#include <QWidget>

namespace Ui {
class ViewLinkKey;
}

class ViewLinkKey : public QWidget
{
    Q_OBJECT

public:
    explicit ViewLinkKey(QWidget *parent = nullptr);
    ~ViewLinkKey();

    void paintEvent(QPaintEvent* event) override;

private:
    Ui::ViewLinkKey *ui;
};

#endif // VIEWLINKKEY_H