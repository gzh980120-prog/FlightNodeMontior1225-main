/****************************************************************************
** Meta object code from reading C++ file 'monitornodeview_iperf_node.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.12)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../secondarydialog/monitornodeview/monitornodeview_iperf_node.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'monitornodeview_iperf_node.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.12. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_monitorNodeView_Iperf_Node_t {
    QByteArrayData data[16];
    char stringdata0[238];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_monitorNodeView_Iperf_Node_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_monitorNodeView_Iperf_Node_t qt_meta_stringdata_monitorNodeView_Iperf_Node = {
    {
QT_MOC_LITERAL(0, 0, 26), // "monitorNodeView_Iperf_Node"
QT_MOC_LITERAL(1, 27, 26), // "on_pushButton_exit_clicked"
QT_MOC_LITERAL(2, 54, 0), // ""
QT_MOC_LITERAL(3, 55, 31), // "on_treeWidget_itemDoubleClicked"
QT_MOC_LITERAL(4, 87, 16), // "QTreeWidgetItem*"
QT_MOC_LITERAL(5, 104, 4), // "item"
QT_MOC_LITERAL(6, 109, 6), // "column"
QT_MOC_LITERAL(7, 116, 16), // "onGetIperfResult"
QT_MOC_LITERAL(8, 133, 6), // "nNode1"
QT_MOC_LITERAL(9, 140, 6), // "nNode2"
QT_MOC_LITERAL(10, 147, 10), // "dBindWidth"
QT_MOC_LITERAL(11, 158, 7), // "dJitter"
QT_MOC_LITERAL(12, 166, 4), // "Lost"
QT_MOC_LITERAL(13, 171, 13), // "onOptBtnClick"
QT_MOC_LITERAL(14, 185, 25), // "on_pushButton_All_clicked"
QT_MOC_LITERAL(15, 211, 26) // "on_pushButton_find_clicked"

    },
    "monitorNodeView_Iperf_Node\0"
    "on_pushButton_exit_clicked\0\0"
    "on_treeWidget_itemDoubleClicked\0"
    "QTreeWidgetItem*\0item\0column\0"
    "onGetIperfResult\0nNode1\0nNode2\0"
    "dBindWidth\0dJitter\0Lost\0onOptBtnClick\0"
    "on_pushButton_All_clicked\0"
    "on_pushButton_find_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_monitorNodeView_Iperf_Node[] = {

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
       3,    2,   45,    2, 0x08 /* Private */,
       7,    5,   50,    2, 0x08 /* Private */,
      13,    0,   61,    2, 0x08 /* Private */,
      14,    0,   62,    2, 0x08 /* Private */,
      15,    0,   63,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4, QMetaType::Int,    5,    6,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Double, QMetaType::Double, QMetaType::Double,    8,    9,   10,   11,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void monitorNodeView_Iperf_Node::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<monitorNodeView_Iperf_Node *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_pushButton_exit_clicked(); break;
        case 1: _t->on_treeWidget_itemDoubleClicked((*reinterpret_cast< QTreeWidgetItem*(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 2: _t->onGetIperfResult((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4])),(*reinterpret_cast< double(*)>(_a[5]))); break;
        case 3: _t->onOptBtnClick(); break;
        case 4: _t->on_pushButton_All_clicked(); break;
        case 5: _t->on_pushButton_find_clicked(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject monitorNodeView_Iperf_Node::staticMetaObject = { {
    &QDialog::staticMetaObject,
    qt_meta_stringdata_monitorNodeView_Iperf_Node.data,
    qt_meta_data_monitorNodeView_Iperf_Node,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *monitorNodeView_Iperf_Node::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *monitorNodeView_Iperf_Node::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_monitorNodeView_Iperf_Node.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int monitorNodeView_Iperf_Node::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
