//
// Created by JokerChau on 2026/12/20.
//

#include "WidgetUtils.h"
#include <QScreen>
#include <QGuiApplication>

void
    WidgetUtils::initProgramRects ( )
    {
        QScreen * mainScreen            = QGuiApplication::primaryScreen ( );
        globalRects [ "ms_full" ]       = mainScreen -> geometry ( );
        globalRects [ "ms_no_taskbar" ] = mainScreen -> availableGeometry ( );
    }

void
    WidgetUtils::addRect ( const QString & rectName , const QRect & rect )
    {
        globalRects [ rectName ] = rect;
    }

QRect
    WidgetUtils::computeNeededRect ( int w , int h , int divisor )
    {
        auto usedWidth = std::min < int >
            (
             globalRects [ "ms_no_taskbar" ] . width ( ) ,
             std::max < int >
             (
              globalRects [ "ms_no_taskbar" ] . width ( ) / divisor ,
              w
             )
            );
        auto usedHeight = std::min < int >
            (
             globalRects [ "ms_no_taskbar" ] . height ( ) ,
             std::max < int >
             (
              globalRects [ "ms_no_taskbar" ] . height ( ) / divisor ,
              h
             )
            );
        auto usedX = globalRects [ "ms_no_taskbar" ] . x ( ) + (
                         globalRects [ "ms_no_taskbar" ] . width ( ) - usedWidth ) / 2;
        auto usedY = globalRects [ "ms_no_taskbar" ] . y ( ) + (
                         globalRects [ "ms_no_taskbar" ] . height ( ) - usedHeight ) / 2;
        return { usedX , usedY , usedWidth , usedHeight };
    }

void
    WidgetUtils::setNeededRect ( int w , int h , int divisor , QWidget * widget , const QString & rectName )
    {
        if ( widget == nullptr )
            return;
        QRect rectNeeded = computeNeededRect ( w , h , divisor );
        widget -> setGeometry ( rectNeeded );
        addRect ( rectName , rectNeeded );
    }
