/****************************************************************************
** Meta object code from reading C++ file 'RegistrarEntradaPage.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../View/RegistrarEntradaPage.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'RegistrarEntradaPage.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN20RegistrarEntradaPageE_t {};
} // unnamed namespace

template <> constexpr inline auto RegistrarEntradaPage::qt_create_metaobjectdata<qt_meta_tag_ZN20RegistrarEntradaPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "RegistrarEntradaPage",
        "consultarRequested",
        "",
        "identificador",
        "zonaCambiada",
        "zona",
        "confirmarRequested",
        "EntradaForm",
        "datos",
        "irDashboardRequested"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'consultarRequested'
        QtMocHelpers::SignalData<void(const QString &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'zonaCambiada'
        QtMocHelpers::SignalData<void(const QString &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Signal 'confirmarRequested'
        QtMocHelpers::SignalData<void(const EntradaForm &)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 7, 8 },
        }}),
        // Signal 'irDashboardRequested'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<RegistrarEntradaPage, qt_meta_tag_ZN20RegistrarEntradaPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject RegistrarEntradaPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20RegistrarEntradaPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20RegistrarEntradaPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN20RegistrarEntradaPageE_t>.metaTypes,
    nullptr
} };

void RegistrarEntradaPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<RegistrarEntradaPage *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->consultarRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 1: _t->zonaCambiada((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->confirmarRequested((*reinterpret_cast<std::add_pointer_t<EntradaForm>>(_a[1]))); break;
        case 3: _t->irDashboardRequested(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (RegistrarEntradaPage::*)(const QString & )>(_a, &RegistrarEntradaPage::consultarRequested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (RegistrarEntradaPage::*)(const QString & )>(_a, &RegistrarEntradaPage::zonaCambiada, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (RegistrarEntradaPage::*)(const EntradaForm & )>(_a, &RegistrarEntradaPage::confirmarRequested, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (RegistrarEntradaPage::*)()>(_a, &RegistrarEntradaPage::irDashboardRequested, 3))
            return;
    }
}

const QMetaObject *RegistrarEntradaPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RegistrarEntradaPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20RegistrarEntradaPageE_t>.strings))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int RegistrarEntradaPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void RegistrarEntradaPage::consultarRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void RegistrarEntradaPage::zonaCambiada(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void RegistrarEntradaPage::confirmarRequested(const EntradaForm & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void RegistrarEntradaPage::irDashboardRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
