/****************************************************************************
** Meta object code from reading C++ file 'monitornodeview_delay_node.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.12)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../secondarydialog/monitornodeview/monitornodeview_delay_node.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'monitornodeview_delay_node.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.12. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_monitorNodeView_Delay_Node_t {
    QByteArrayData data[14];
    char stringdata0[193];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_monitorNodeView_Delay_Node_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_monitorNodeView_Delay_Node_t qt_meta_stringdata_monitorNodeView_Delay_Node = {
    {
QT_MOC_LITERAL(0, 0, 26), // "monitorNodeView_Delay_Node"
QT_MOC_LITERAL(1, 27, 26), // "on_pushButton_exit_clicked"
QT_MOC_LITERAL(2, 54, 0), // ""
QT_MOC_LITERAL(3, 55, 17), // "on_pb_add_clicked"
QT_MOC_LITERAL(4, 73, 17), // "on_pb_avg_clicked"
QT_MOC_LITERAL(5, 91, 18), // "onOutTimeDelatInfo"
QT_MOC_LITERAL(6, 110, 16), // "onGetDelayResult"
QT_MOC_LITERAL(7, 127, 6), // "nStart"
QT_MOC_LITERAL(8, 134, 4), // "nEnd"
QT_MOC_LITERAL(9, 139, 4), // "nPer"
QT_MOC_LITERAL(10, 144, 4), // "nNum"
QT_MOC_LITERAL(11, 149, 15), // "QVector<double>"
QT_MOC_LITERAL(12, 165, 7), // "vecData"
QT_MOC_LITERAL(13, 173, 19) // "on_pb_clear_clicked"

    },
    "monitorNodeView_Delay_Node\0"
    "on_pushButton_exit_clicked\0\0"
    "on_pb_add_clicked\0on_pb_avg_clicked\0"
    "onOutTimeDelatInfo\0onGetDelayResult\0"
    "nStart\0nEnd\0nPer\0nNum\0QVector<double>\0"
    "vecData\0on_pb_clear_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_monitorNodeView_Delay_Node[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   44,    2, 0x08 /* Private */,
       3,    0,   45,    2, 0x08 /* Private */,
       4,    0,   46,    2, 0x08 /* Private */,
       5,    0,   47,    2, 0x08 /* Private */,
       6,    5,   48,    2, 0x08 /* Private */,
      13,    0,   59,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int, QMetaType::Int, 0x80000000 | 11,    7,    8,    9,   10,   12,
    QMetaType::Void,

       0        // eod
};

void monitorNodeView_Delay_Node::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<monitorNodeView_Delay_Node *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_pushButton_exit_clicked(); break;
        case 1: _t->on_pb_add_clicked(); break;
        case 2: _t->on_pb_avg_clicked(); break;
        case 3: _t->onOutTimeDelatInfo(); break;
        case 4: _t->onGetDelayResult((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3])),(*reinterpret_cast< int(*)>(_a[4])),(*reinterpret_cast< QVector<double>(*)>(_a[5]))); break;
        case 5: _t->on_pb_clear_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 4:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 4:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QVector<double> >(); break;
            }
            break;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject monitorNodeView_Delay_Node::staticMetaObject = { {
    &QDialog::staticMetaObject,
    qt_meta_stringdata_monitorNodeView_Delay_Node.data,
    qt_meta_data_monitorNodeView_Delay_Node,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *monitorNodeView_Delay_Node::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *monitorNodeView_Delay_Node::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_monitorNodeView_Delay_Node.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int monitorNodeView_Delay_Node::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
