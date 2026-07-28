/****************************************************************************
** Meta object code from reading C++ file 'FlightNodeMonitorManagement.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.12)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../FlightNodeMonitorManagement.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FlightNodeMonitorManagement.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.12. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_FlightNodeMonitorManagement_t {
    QByteArrayData data[22];
    char stringdata0[400];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_FlightNodeMonitorManagement_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_FlightNodeMonitorManagement_t qt_meta_stringdata_FlightNodeMonitorManagement = {
    {
QT_MOC_LITERAL(0, 0, 27), // "FlightNodeMonitorManagement"
QT_MOC_LITERAL(1, 28, 27), // "updateFlightNodeFromNetInfo"
QT_MOC_LITERAL(2, 56, 0), // ""
QT_MOC_LITERAL(3, 57, 22), // "curSelectedNodeChanged"
QT_MOC_LITERAL(4, 80, 14), // "addNewNodeInfo"
QT_MOC_LITERAL(5, 95, 18), // "nodeDisconnectSign"
QT_MOC_LITERAL(6, 114, 16), // "resetAllNodeInfo"
QT_MOC_LITERAL(7, 131, 20), // "nodeLinkStatusUpdate"
QT_MOC_LITERAL(8, 152, 43), // "QMap<MonitorNodeLink,MonitorN..."
QT_MOC_LITERAL(9, 196, 17), // "lossMatrixUpdated"
QT_MOC_LITERAL(10, 214, 17), // "allNodeRectUpdate"
QT_MOC_LITERAL(11, 232, 13), // "inNodeWarning"
QT_MOC_LITERAL(12, 246, 12), // "NODE_WARNING"
QT_MOC_LITERAL(13, 259, 15), // "inNodeWarningEx"
QT_MOC_LITERAL(14, 275, 15), // "NODE_WARNING_EX"
QT_MOC_LITERAL(15, 291, 14), // "outNodeWarning"
QT_MOC_LITERAL(16, 306, 14), // "getIperfResult"
QT_MOC_LITERAL(17, 321, 13), // "getJIDSResult"
QT_MOC_LITERAL(18, 335, 12), // "questChanged"
QT_MOC_LITERAL(19, 348, 14), // "getDelayResult"
QT_MOC_LITERAL(20, 363, 15), // "QVector<double>"
QT_MOC_LITERAL(21, 379, 20) // "nodeFlowTableUpdated"

    },
    "FlightNodeMonitorManagement\0"
    "updateFlightNodeFromNetInfo\0\0"
    "curSelectedNodeChanged\0addNewNodeInfo\0"
    "nodeDisconnectSign\0resetAllNodeInfo\0"
    "nodeLinkStatusUpdate\0"
    "QMap<MonitorNodeLink,MonitorNodeLinkStatus>\0"
    "lossMatrixUpdated\0allNodeRectUpdate\0"
    "inNodeWarning\0NODE_WARNING\0inNodeWarningEx\0"
    "NODE_WARNING_EX\0outNodeWarning\0"
    "getIperfResult\0getJIDSResult\0questChanged\0"
    "getDelayResult\0QVector<double>\0"
    "nodeFlowTableUpdated"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_FlightNodeMonitorManagement[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      16,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      16,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   94,    2, 0x06 /* Public */,
       3,    0,   99,    2, 0x06 /* Public */,
       4,    1,  100,    2, 0x06 /* Public */,
       5,    1,  103,    2, 0x06 /* Public */,
       6,    0,  106,    2, 0x06 /* Public */,
       7,    1,  107,    2, 0x06 /* Public */,
       9,    0,  110,    2, 0x06 /* Public */,
      10,    0,  111,    2, 0x06 /* Public */,
      11,    1,  112,    2, 0x06 /* Public */,
      13,    1,  115,    2, 0x06 /* Public */,
      15,    0,  118,    2, 0x06 /* Public */,
      16,    5,  119,    2, 0x06 /* Public */,
      17,    0,  130,    2, 0x06 /* Public */,
      18,    1,  131,    2, 0x06 /* Public */,
      19,    5,  134,    2, 0x06 /* Public */,
      21,    1,  145,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::QByteArray,    2,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 8,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 12,    2,
    QMetaType::Void, 0x80000000 | 14,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Double, QMetaType::Double, QMetaType::Double,    2,    2,    2,    2,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int, QMetaType::Int, 0x80000000 | 20,    2,    2,    2,    2,    2,
    QMetaType::Void, QMetaType::Int,    2,

       0        // eod
};

void FlightNodeMonitorManagement::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<FlightNodeMonitorManagement *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->updateFlightNodeFromNetInfo((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< QByteArray(*)>(_a[2]))); break;
        case 1: _t->curSelectedNodeChanged(); break;
        case 2: _t->addNewNodeInfo((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->nodeDisconnectSign((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->resetAllNodeInfo(); break;
        case 5: _t->nodeLinkStatusUpdate((*reinterpret_cast< QMap<MonitorNodeLink,MonitorNodeLinkStatus>(*)>(_a[1]))); break;
        case 6: _t->lossMatrixUpdated(); break;
        case 7: _t->allNodeRectUpdate(); break;
        case 8: _t->inNodeWarning((*reinterpret_cast< NODE_WARNING(*)>(_a[1]))); break;
        case 9: _t->inNodeWarningEx((*reinterpret_cast< NODE_WARNING_EX(*)>(_a[1]))); break;
        case 10: _t->outNodeWarning(); break;
        case 11: _t->getIperfResult((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4])),(*reinterpret_cast< double(*)>(_a[5]))); break;
        case 12: _t->getJIDSResult(); break;
        case 13: _t->questChanged((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 14: _t->getDelayResult((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3])),(*reinterpret_cast< int(*)>(_a[4])),(*reinterpret_cast< QVector<double>(*)>(_a[5]))); break;
        case 15: _t->nodeFlowTableUpdated((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 14:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 4:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QVector<double> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (FlightNodeMonitorManagement::*)(int , QByteArray );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::updateFlightNodeFromNetInfo)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::curSelectedNodeChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::addNewNodeInfo)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::nodeDisconnectSign)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::resetAllNodeInfo)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(QMap<MonitorNodeLink,MonitorNodeLinkStatus> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::nodeLinkStatusUpdate)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::lossMatrixUpdated)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::allNodeRectUpdate)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(NODE_WARNING );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::inNodeWarning)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(NODE_WARNING_EX );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::inNodeWarningEx)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::outNodeWarning)) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(int , int , double , double , double );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::getIperfResult)) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::getJIDSResult)) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::questChanged)) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(int , int , int , int , QVector<double> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::getDelayResult)) {
                *result = 14;
                return;
            }
        }
        {
            using _t = void (FlightNodeMonitorManagement::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FlightNodeMonitorManagement::nodeFlowTableUpdated)) {
                *result = 15;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject FlightNodeMonitorManagement::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_FlightNodeMonitorManagement.data,
    qt_meta_data_FlightNodeMonitorManagement,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *FlightNodeMonitorManagement::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FlightNodeMonitorManagement::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_FlightNodeMonitorManagement.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int FlightNodeMonitorManagement::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void FlightNodeMonitorManagement::updateFlightNodeFromNetInfo(int _t1, QByteArray _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void FlightNodeMonitorManagement::curSelectedNodeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void FlightNodeMonitorManagement::addNewNodeInfo(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void FlightNodeMonitorManagement::nodeDisconnectSign(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void FlightNodeMonitorManagement::resetAllNodeInfo()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void FlightNodeMonitorManagement::nodeLinkStatusUpdate(QMap<MonitorNodeLink,MonitorNodeLinkStatus> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void FlightNodeMonitorManagement::lossMatrixUpdated()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void FlightNodeMonitorManagement::allNodeRectUpdate()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void FlightNodeMonitorManagement::inNodeWarning(NODE_WARNING _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void FlightNodeMonitorManagement::inNodeWarningEx(NODE_WARNING_EX _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void FlightNodeMonitorManagement::outNodeWarning()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}

// SIGNAL 11
void FlightNodeMonitorManagement::getIperfResult(int _t1, int _t2, double _t3, double _t4, double _t5)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)), const_cast<void*>(reinterpret_cast<const void*>(&_t5)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 12
void FlightNodeMonitorManagement::getJIDSResult()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void FlightNodeMonitorManagement::questChanged(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// SIGNAL 14
void FlightNodeMonitorManagement::getDelayResult(int _t1, int _t2, int _t3, int _t4, QVector<double> _t5)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)), const_cast<void*>(reinterpret_cast<const void*>(&_t5)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// SIGNAL 15
void FlightNodeMonitorManagement::nodeFlowTableUpdated(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
