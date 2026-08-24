/*
  This file is part of KDDockWidgets.

  SPDX-FileCopyrightText: 2019 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
  Author: Sérgio Martins <sergio.martins@kdab.com>

  SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only

  Contact KDAB at <info@kdab.com> for commercial licensing options.
*/


#ifndef KD_LAYOUT_SAVER_INSTANTIATOR_P_H
#define KD_LAYOUT_SAVER_INSTANTIATOR_P_H

#include "LayoutSaver.h"

#include <QObject>
#include <QQmlEngine>

QT_BEGIN_NAMESPACE
class QQuickItem;
QT_END_NAMESPACE

namespace KDDockWidgets {


/**
 * @brief A QObject wrapper around LayoutSaver so it can be used in QML.
 * Use it from QML, like: LayoutSaver { id: saver }
 * For C++, just use KDDockWidgets::LayoutSaver directly
 */
class DOCKS_EXPORT LayoutSaverInstantiator : public QObject, public LayoutSaver
{
    Q_OBJECT
    QML_NAMED_ELEMENT(LayoutSaver)
    Q_PROPERTY(QVector<QString> affinities READ affinities WRITE setAffinities NOTIFY affinitiesChanged)
    /// When true, restoreFromFile() restores with RestoreOption_RelativeToMainWindow:
    /// the main window's geometry/state is left untouched and the layout is scaled
    /// relative to the current main-window size. Defaults to false (legacy behavior:
    /// the saved main-window geometry is restored, resizing the window).
    Q_PROPERTY(bool restoreRelativeToMainWindow READ restoreRelativeToMainWindow WRITE setRestoreRelativeToMainWindow NOTIFY restoreRelativeToMainWindowChanged)
public:
    explicit LayoutSaverInstantiator(QObject *parent = nullptr);
    ~LayoutSaverInstantiator() override;

    QVector<QString> affinities() const;
    void setAffinities(const QVector<QString> &);

    bool restoreRelativeToMainWindow() const;
    void setRestoreRelativeToMainWindow(bool);

    Q_INVOKABLE bool saveToFile(const QString &jsonFilename);
    Q_INVOKABLE bool restoreFromFile(const QString &jsonFilename);
Q_SIGNALS:
    void affinitiesChanged();
    void restoreRelativeToMainWindowChanged();

private:
    bool m_restoreRelativeToMainWindow = false;
};

}

#endif
