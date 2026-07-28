#include "monitornodeviewdialog.h"
#include "ui_monitornodeviewdialog.h"

#include <QKeyEvent>
#include <QMessageBox>

#include "FlightNodeMonitorManagement.h"
#include "execonfigmanagement.h"

monitorNodeViewDialog::monitorNodeViewDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::monitorNodeViewDialog),
    m_stackedLayout(nullptr),
    m_graphicsView(nullptr)
#ifdef USE_WEBENGINE
    , m_mapView(nullptr)
#endif
{
    ui->setupUi(this);

    setWindowState(Qt::WindowState::WindowMaximized);
    setWindowFlag(Qt::WindowType::FramelessWindowHint);

    ExeConfigManagement* cfg = ExeConfigManagement::instance();

#ifdef USE_WEBENGINE
    if(cfg->isMapMode())
    {
        m_stackedLayout = new QStackedLayout(this);
        m_stackedLayout->setStackingMode(QStackedLayout::StackAll);
        m_stackedLayout->setContentsMargins(0, 0, 0, 0);

        m_graphicsView = new CGraphicsViewForAllNode(this);
        m_mapView = new MapView(this);
        
        ExeConfigManagement::MapBackgroundConfig mapCfg = cfg->getMapBackgroundConfig();
        if(!mapCfg.htmlPath.isEmpty())
            m_mapView->setUrl(QUrl(mapCfg.htmlPath));

        m_stackedLayout->addWidget(m_mapView);
        m_stackedLayout->addWidget(m_graphicsView);

        m_graphicsView->setShowUIWidgets(true);
        m_graphicsView->setTopoShowMode(1);
        m_graphicsView->setStyleSheet("background: transparent; border: none;");
        m_graphicsView->setFrameShape(QFrame::NoFrame);
        m_graphicsView->setBackgroundBrush(Qt::transparent);
        m_graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_graphicsView->setDragMode(QGraphicsView::NoDrag);
        m_graphicsView->raise();

        connect(m_graphicsView, &CGraphicsViewForAllNode::wheelZoomRequested,
                m_mapView, &MapView::handleWheelZoom);
        connect(m_graphicsView, &CGraphicsViewForAllNode::mapPanRequested,
                m_mapView, &MapView::handleMapPan);
        connect(m_graphicsView, &CGraphicsViewForAllNode::mapProjectionRequested,
                m_mapView, &MapView::projectGeoPoints);
        connect(m_mapView, &MapView::mapPointsProjected,
                m_graphicsView, &CGraphicsViewForAllNode::onMapPointsProjected);
    }
    else
#endif
    {
        m_graphicsView = new CGraphicsViewForAllNode(this);
        ExeConfigManagement::ImageBackgroundConfig imgCfg = cfg->getImageBackgroundConfig();
        m_graphicsView->setBackgroundBrush(QPixmap(imgCfg.imagePath));
        
        m_graphicsView->setShowUIWidgets(true);
        m_graphicsView->setTopoShowMode(1);
        
        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(m_graphicsView);
    }
}

monitorNodeViewDialog::~monitorNodeViewDialog()
{
    delete ui;
}

void monitorNodeViewDialog::reject()
{
    int nChoose = 0;
    nChoose = QMessageBox::question(this, "退出", QString("确认退出监控平台?"), QMessageBox::Yes, QMessageBox::No);

    if(nChoose == QMessageBox::Yes)
        accept();
}

void monitorNodeViewDialog::keyPressEvent(QKeyEvent * event)
{
    QDialog::keyPressEvent(event);
}
