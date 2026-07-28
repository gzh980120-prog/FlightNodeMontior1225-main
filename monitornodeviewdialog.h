#ifndef monitorNODEVIEWDIALOG_H
#define monitorNODEVIEWDIALOG_H

#include <QDialog>
#include <QStackedLayout>
#include "graphicsviewtool/cgraphicsviewforallnode.h"

#ifdef USE_WEBENGINE
#include "graphicsviewtool/mapview.h"
#endif

namespace Ui {
class monitorNodeViewDialog;
}

class monitorNodeViewDialog : public QDialog
{
    Q_OBJECT

public:
    explicit monitorNodeViewDialog(QWidget *parent = 0);
    ~monitorNodeViewDialog();

public slots:
    void reject() override;

private slots:
    void keyPressEvent(QKeyEvent*) override;

public:
    QStackedLayout *m_stackedLayout;
    CGraphicsViewForAllNode *m_graphicsView;

#ifdef USE_WEBENGINE
    MapView *m_mapView;
#endif

private:
    Ui::monitorNodeViewDialog *ui;
};

#endif // monitorNODEVIEWDIALOG_H