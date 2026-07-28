/****************************************************************************
** Meta object code from reading C++ file 'viewtopmenu.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.12)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../graphicsviewtool/viewforallnode/viewtopmenu.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'viewtopmenu.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.12. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ViewTopMenu_t {
    QByteArrayData data[15];
    char stringdata0[299];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ViewTopMenu_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ViewTopMenu_t qt_meta_stringdata_ViewTopMenu = {
    {
QT_MOC_LITERAL(0, 0, 11), // "ViewTopMenu"
QT_MOC_LITERAL(1, 12, 18), // "switchTopoShowMode"
QT_MOC_LITERAL(2, 31, 0), // ""
QT_MOC_LITERAL(3, 32, 26), // "switchViewItemDistribution"
QT_MOC_LITERAL(4, 59, 17), // "switchRouteChoose"
QT_MOC_LITERAL(5, 77, 10), // "on_TimeOut"
QT_MOC_LITERAL(6, 88, 26), // "on_pushButton_Link_clicked"
QT_MOC_LITERAL(7, 115, 26), // "on_pushButton_Flow_clicked"
QT_MOC_LITERAL(8, 142, 27), // "on_pushButton_Route_clicked"
QT_MOC_LITERAL(9, 170, 31), // "on_comboBox_currentIndexChanged"
QT_MOC_LITERAL(10, 202, 5), // "index"
QT_MOC_LITERAL(11, 208, 28), // "on_pushButton_comput_clicked"
QT_MOC_LITERAL(12, 237, 18), // "onQuestNameChanged"
QT_MOC_LITERAL(13, 256, 4), // "name"
QT_MOC_LITERAL(14, 261, 37) // "on_comboBox_route_currentInde..."

    },
    "ViewTopMenu\0switchTopoShowMode\0\0"
    "switchViewItemDistribution\0switchRouteChoose\0"
    "on_TimeOut\0on_pushButton_Link_clicked\0"
    "on_pushButton_Flow_clicked\0"
    "on_pushButton_Route_clicked\0"
    "on_comboBox_currentIndexChanged\0index\0"
    "on_pushButton_comput_clicked\0"
    "onQuestNameChanged\0name\0"
    "on_comboBox_route_currentIndexChanged"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ViewTopMenu[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   69,    2, 0x06 /* Public */,
       3,    1,   72,    2, 0x06 /* Public */,
       4,    1,   75,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   78,    2, 0x08 /* Private */,
       6,    0,   79,    2, 0x08 /* Private */,
       7,    0,   80,    2, 0x08 /* Private */,
       8,    0,   81,    2, 0x08 /* Private */,
       9,    1,   82,    2, 0x08 /* Private */,
      11,    0,   85,    2, 0x08 /* Private */,
      12,    1,   86,    2, 0x08 /* Private */,
      14,    1,   89,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   13,
    QMetaType::Void, QMetaType::Int,   10,

       0        // eod
};

void ViewTopMenu::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ViewTopMenu *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->switchTopoShowMode((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->switchViewItemDistribution((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->switchRouteChoose((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->on_TimeOut(); break;
        case 4: _t->on_pushButton_Link_clicked(); break;
        case 5: _t->on_pushButton_Flow_clicked(); break;
        case 6: _t->on_pushButton_Route_clicked(); break;
        case 7: _t->on_comboBox_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->on_pushButton_comput_clicked(); break;
        case 9: _t->onQuestNameChanged((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 10: _t->on_comboBox_route_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ViewTopMenu::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ViewTopMenu::switchTopoShowMode)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ViewTopMenu::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ViewTopMenu::switchViewItemDistribution)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ViewTopMenu::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ViewTopMenu::switchRouteChoose)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject ViewTopMenu::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_ViewTopMenu.data,
    qt_meta_data_ViewTopMenu,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ViewTopMenu::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ViewTopMenu::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ViewTopMenu.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ViewTopMenu::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void ViewTopMenu::switchTopoShowMode(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void ViewTopMenu::switchViewItemDistribution(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void ViewTopMenu::switchRouteChoose(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
