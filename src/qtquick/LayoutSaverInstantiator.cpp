/*
  This file is part of KDDockWidgets.

  SPDX-FileCopyrightText: 2019 Klarälvdalens Datakonsult AB, a KDAB Group company <info@kdab.com>
  Author: Sérgio Martins <sergio.martins@kdab.com>

  SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only

  Contact KDAB at <info@kdab.com> for commercial licensing options.
*/

#include "LayoutSaverInstantiator.h"
#include "core/LayoutSaver_p.h"

using namespace KDDockWidgets;

LayoutSaverInstantiator::LayoutSaverInstantiator(QObject *parent)
    : QObject(parent)
{
}

LayoutSaverInstantiator::~LayoutSaverInstantiator()
{
}

bool LayoutSaverInstantiator::saveToFile(const QString &jsonFilename)
{
    return LayoutSaver::saveToFile(jsonFilename);
}

bool LayoutSaverInstantiator::restoreFromFile(const QString &jsonFilename)
{
    if (m_restoreRelativeToMainWindow) {
        // Base LayoutSaver only accepts restore options at construction, so run the
        // restore through a stack saver carrying RestoreOption_RelativeToMainWindow.
        // That sets SkipMainWindowGeometry, leaving the main window's size/state
        // untouched (no un-maximize/resize on restore) and scaling the layout to the
        // live window instead.
        LayoutSaver saver(RestoreOption_RelativeToMainWindow);
        saver.setAffinityNames(affinities());
        return saver.restoreFromFile(jsonFilename);
    }
    return LayoutSaver::restoreFromFile(jsonFilename);
}

bool LayoutSaverInstantiator::restoreRelativeToMainWindow() const
{
    return m_restoreRelativeToMainWindow;
}

void LayoutSaverInstantiator::setRestoreRelativeToMainWindow(bool relative)
{
    if (m_restoreRelativeToMainWindow == relative)
        return;
    m_restoreRelativeToMainWindow = relative;
    Q_EMIT restoreRelativeToMainWindowChanged();
}

QVector<QString> LayoutSaverInstantiator::affinities() const
{
    return dptr()->m_affinityNames;
}

void LayoutSaverInstantiator::setAffinities(const QVector<QString> &affinities)
{
    setAffinityNames(affinities);
    Q_EMIT affinitiesChanged();
}
