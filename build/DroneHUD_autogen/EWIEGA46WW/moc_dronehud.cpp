/****************************************************************************
** Meta object code from reading C++ file 'dronehud.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../dronehud.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dronehud.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DroneHUD_t {
    const uint offsetsAndSize[42];
    char stringdata0[249];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_DroneHUD_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_DroneHUD_t qt_meta_stringdata_DroneHUD = {
    {
QT_MOC_LITERAL(0, 8), // "DroneHUD"
QT_MOC_LITERAL(9, 14), // "headingChanged"
QT_MOC_LITERAL(24, 0), // ""
QT_MOC_LITERAL(25, 7), // "heading"
QT_MOC_LITERAL(33, 12), // "pitchChanged"
QT_MOC_LITERAL(46, 5), // "pitch"
QT_MOC_LITERAL(52, 11), // "rollChanged"
QT_MOC_LITERAL(64, 4), // "roll"
QT_MOC_LITERAL(69, 23), // "connectionStatusChanged"
QT_MOC_LITERAL(93, 9), // "connected"
QT_MOC_LITERAL(103, 14), // "messageChanged"
QT_MOC_LITERAL(118, 7), // "message"
QT_MOC_LITERAL(126, 14), // "connectToDrone"
QT_MOC_LITERAL(141, 7), // "address"
QT_MOC_LITERAL(149, 4), // "port"
QT_MOC_LITERAL(154, 10), // "disconnect"
QT_MOC_LITERAL(165, 23), // "processPendingDatagrams"
QT_MOC_LITERAL(189, 15), // "checkConnection"
QT_MOC_LITERAL(205, 13), // "sendHeartbeat"
QT_MOC_LITERAL(219, 17), // "requestDataStream"
QT_MOC_LITERAL(237, 11) // "isConnected"

    },
    "DroneHUD\0headingChanged\0\0heading\0"
    "pitchChanged\0pitch\0rollChanged\0roll\0"
    "connectionStatusChanged\0connected\0"
    "messageChanged\0message\0connectToDrone\0"
    "address\0port\0disconnect\0processPendingDatagrams\0"
    "checkConnection\0sendHeartbeat\0"
    "requestDataStream\0isConnected"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DroneHUD[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       5,  105, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   80,    2, 0x06,    6 /* Public */,
       4,    1,   83,    2, 0x06,    8 /* Public */,
       6,    1,   86,    2, 0x06,   10 /* Public */,
       8,    1,   89,    2, 0x06,   12 /* Public */,
      10,    1,   92,    2, 0x06,   14 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      12,    2,   95,    2, 0x0a,   16 /* Public */,
      15,    0,  100,    2, 0x0a,   19 /* Public */,
      16,    0,  101,    2, 0x08,   20 /* Private */,
      17,    0,  102,    2, 0x08,   21 /* Private */,
      18,    0,  103,    2, 0x08,   22 /* Private */,
      19,    0,  104,    2, 0x08,   23 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Float,    3,
    QMetaType::Void, QMetaType::Float,    5,
    QMetaType::Void, QMetaType::Float,    7,
    QMetaType::Void, QMetaType::Bool,    9,
    QMetaType::Void, QMetaType::QString,   11,

 // slots: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   13,   14,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       3, QMetaType::Float, 0x00015001, uint(0), 0,
       5, QMetaType::Float, 0x00015001, uint(1), 0,
       7, QMetaType::Float, 0x00015001, uint(2), 0,
      20, QMetaType::Bool, 0x00015001, uint(3), 0,
      11, QMetaType::QString, 0x00015001, uint(4), 0,

       0        // eod
};

void DroneHUD::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DroneHUD *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->headingChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 1: _t->pitchChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 2: _t->rollChanged((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 3: _t->connectionStatusChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->messageChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->connectToDrone((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 6: _t->disconnect(); break;
        case 7: _t->processPendingDatagrams(); break;
        case 8: _t->checkConnection(); break;
        case 9: _t->sendHeartbeat(); break;
        case 10: _t->requestDataStream(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DroneHUD::*)(float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DroneHUD::headingChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DroneHUD::*)(float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DroneHUD::pitchChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (DroneHUD::*)(float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DroneHUD::rollChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (DroneHUD::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DroneHUD::connectionStatusChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (DroneHUD::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DroneHUD::messageChanged)) {
                *result = 4;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<DroneHUD *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< float*>(_v) = _t->heading(); break;
        case 1: *reinterpret_cast< float*>(_v) = _t->pitch(); break;
        case 2: *reinterpret_cast< float*>(_v) = _t->roll(); break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->isConnected(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->message(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
#endif // QT_NO_PROPERTIES
}

const QMetaObject DroneHUD::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_DroneHUD.offsetsAndSize,
    qt_meta_data_DroneHUD,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_DroneHUD_t
, QtPrivate::TypeAndForceComplete<float, std::true_type>, QtPrivate::TypeAndForceComplete<float, std::true_type>, QtPrivate::TypeAndForceComplete<float, std::true_type>, QtPrivate::TypeAndForceComplete<bool, std::true_type>, QtPrivate::TypeAndForceComplete<QString, std::true_type>, QtPrivate::TypeAndForceComplete<DroneHUD, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *DroneHUD::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DroneHUD::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DroneHUD.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int DroneHUD::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 11;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void DroneHUD::headingChanged(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DroneHUD::pitchChanged(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void DroneHUD::rollChanged(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void DroneHUD::connectionStatusChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void DroneHUD::messageChanged(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
