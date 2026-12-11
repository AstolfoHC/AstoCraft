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

#include "AstoCraftLightTheme.h"

#include <QObject>

QString AstoCraftLightTheme::id()
{
    return QStringLiteral("astocraft_light");
}

QString AstoCraftLightTheme::name()
{
    return QObject::tr("AstoCraft Light");
}

QString AstoCraftLightTheme::tooltip()
{
    return QObject::tr("Warm light interface with graphite text and crimson accents.");
}

QPalette AstoCraftLightTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(246, 243, 241));
    palette.setColor(QPalette::WindowText, QColor(27, 27, 29));
    palette.setColor(QPalette::Base, QColor(255, 255, 255));
    palette.setColor(QPalette::AlternateBase, QColor(239, 234, 231));
    palette.setColor(QPalette::ToolTipBase, QColor(255, 255, 255));
    palette.setColor(QPalette::ToolTipText, QColor(27, 27, 29));
    palette.setColor(QPalette::Text, QColor(27, 27, 29));
    palette.setColor(QPalette::Button, QColor(233, 226, 222));
    palette.setColor(QPalette::ButtonText, QColor(27, 27, 29));
    palette.setColor(QPalette::BrightText, QColor(0, 0, 0));
    palette.setColor(QPalette::Link, QColor(196, 18, 48));
    palette.setColor(QPalette::Highlight, QColor(196, 18, 48));
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    palette.setColor(QPalette::PlaceholderText, QColor(138, 132, 128));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AstoCraftLightTheme::fadeAmount()
{
    return 0.5;
}

QColor AstoCraftLightTheme::fadeColor()
{
    return QColor(255, 255, 255);
}
