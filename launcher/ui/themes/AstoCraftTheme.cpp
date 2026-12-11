// SPDX-License-Identifier: GPL-3.0-only
/*
 *  AstoCraft - Minecraft Launcher
 *  Copyright (C) 2026 AstoCraft Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "AstoCraftTheme.h"

#include <QObject>

QString AstoCraftTheme::id()
{
    return QStringLiteral("astocraft");
}

QString AstoCraftTheme::name()
{
    return QObject::tr("AstoCraft Dark");
}

QString AstoCraftTheme::tooltip()
{
    return QObject::tr("Black and charcoal interface with crimson accents.");
}

QPalette AstoCraftTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(11, 11, 13));
    palette.setColor(QPalette::WindowText, QColor(232, 230, 227));
    palette.setColor(QPalette::Base, QColor(8, 8, 10));
    palette.setColor(QPalette::AlternateBase, QColor(23, 23, 27));
    palette.setColor(QPalette::ToolTipBase, QColor(23, 23, 27));
    palette.setColor(QPalette::ToolTipText, QColor(232, 230, 227));
    palette.setColor(QPalette::Text, QColor(214, 211, 207));
    palette.setColor(QPalette::Button, QColor(36, 36, 41));
    palette.setColor(QPalette::ButtonText, QColor(232, 230, 227));
    palette.setColor(QPalette::BrightText, QColor(255, 255, 255));
    palette.setColor(QPalette::Link, QColor(255, 93, 108));
    palette.setColor(QPalette::Highlight, QColor(216, 30, 63));
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    palette.setColor(QPalette::PlaceholderText, QColor(120, 118, 116));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AstoCraftTheme::fadeAmount()
{
    return 0.5;
}

QColor AstoCraftTheme::fadeColor()
{
    return QColor(18, 18, 22);
}
