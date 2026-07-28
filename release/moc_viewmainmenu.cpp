/****************************************************************************
** Meta object code from reading C++ file 'viewmainmenu.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.12)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../graphicsviewtool/viewforallnode/viewmainmenu.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'viewmainmenu.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.12. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ViewMainMenu_t {
    QByteArrayData data[20];
    char stringdata0[337];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ViewMainMenu_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ViewMainMenu_t qt_meta_stringdata_ViewMainMenu = {
    {
QT_MOC_LITERAL(0, 0, 12), // "ViewMainMenu"
QT_MOC_LITERAL(1, 13, 24), // "onCurSelectedNodeChanged"
QT_MOC_LITERAL(2, 38, 0), // ""
QT_MOC_LITERAL(3, 39, 16), // "onAddNodeWarning"
QT_MOC_LITERAL(4, 56, 12), // "NODE_WARNING"
QT_MOC_LITERAL(5, 69, 4), // "warn"
QT_MOC_LITERAL(6, 74, 18), // "onAddNodeWarningEx"
QT_MOC_LITERAL(7, 93, 15), // "NODE_WARNING_EX"
QT_MOC_LITERAL(8, 109, 16), // "onNodeDisconnect"
QT_MOC_LITERAL(9, 126, 4), // "node"
QT_MOC_LITERAL(10, 131, 9), // "onTimeOut"
QT_MOC_LITERAL(11, 141, 23), // "on_pushButton_2_clicked"
QT_MOC_LITERAL(12, 165, 23), // "on_pushButton_4_clicked"
QT_MOC_LITERAL(13, 189, 23), // "on_pushButton_3_clicked"
QT_MOC_LITERAL(14, 213, 21), // "on_pushButton_clicked"
QT_MOC_LITERAL(15, 235, 23), // "on_pushButton_5_clicked"
QT_MOC_LITERAL(16, 259, 23), // "on_pushButton_6_clicked"
QT_MOC_LITERAL(17, 283, 35), // "on_treeWidget_Warning_doubleC..."
QT_MOC_LITERAL(18, 319, 11), // "QModelIndex"
QT_MOC_LITERAL(19, 331, 5) // "index"

    },
    "ViewMainMenu\0onCurSelectedNodeChanged\0"
    "\0onAddNodeWarning\0NODE_WARNING\0warn\0"
    "onAddNodeWarningEx\0NODE_WARNING_EX\0"
    "onNodeDisconnect\0node\0onTimeOut\0"
    "on_pushButton_2_clicked\0on_pushButton_4_clicked\0"
    "on_pushButton_3_clicked\0on_pushButton_clicked\0"
    "on_pushButton_5_clicked\0on_pushButton_6_clicked\0"
    "on_treeWidget_Warning_doubleClicked\0"
    "QModelIndex\0index"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ViewMainMenu[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   74,    2, 0x09 /* Protected */,
       3,    1,   75,    2, 0x09 /* Protected */,
       6,    1,   78,    2, 0x09 /* Protected */,
       8,    1,   81,    2, 0x09 /* Protected */,
      10,    0,   84,    2, 0x09 /* Protected */,
      11,    0,   85,    2, 0x08 /* Private */,
      12,    0,   86,    2, 0x08 /* Private */,
      13,    0,   87,    2, 0x08 /* Private */,
      14,    0,   88,    2, 0x08 /* Private */,
      15,    0,   89,    2, 0x08 /* Private */,
      16,    0,   90,    2, 0x08 /* Private */,
      17,    1,   91,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 7,    5,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 18,   19,

       0        // eod
};

void ViewMainMenu::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ViewMainMenu *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onCurSelectedNodeChanged(); break;
        case 1: _t->onAddNodeWarning((*reinterpret_cast< NODE_WARNING(*)>(_a[1]))); break;
        case 2: _t->onAddNodeWarningEx((*reinterpret_cast< NODE_WARNING_EX(*)>(_a[1]))); break;
        case 3: _t->onNodeDisconnect((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->onTimeOut(); break;
        case 5: _t->on_pushButton_2_clicked(); break;
        case 6: _t->on_pushButton_4_clicked(); break;
        case 7: _t->on_pushButton_3_clicked(); break;
        case 8: _t->on_pushButton_clicked(); break;
        case 9: _t->on_pushButton_5_clicked(); break;
        case 10: _t->on_pushButton_6_clicked(); break;
        case 11: _t->on_treeWidget_Warning_doubleClicked((*reinterpret_cast< const QModelIndex(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject ViewMainMenu::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_ViewMainMenu.data,
    qt_meta_data_ViewMainMenu,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ViewMainMenu::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ViewMainMenu::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ViewMainMenu.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ViewMainMenu::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 12;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
