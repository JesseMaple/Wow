//
// Created by JokerChau on 2026/12/20.
//

#include "Wow.h"
#include "WidgetUtils.h"

void
    Wow::setRect ( )
    {
        WidgetUtils::initProgramRects ( );
        WidgetUtils::setNeededRect ( 800 , 600 , 2 , this , "mainWindow" );
    }

void
    setMainLayout ( ) { }

Wow::Wow ( QWidget * parent )
    :
    QMainWindow ( parent )
    {
        setRect ( );
        setWindowTitle ( "Wow" );

        centralWidget = new QWidget ( this );
        setCentralWidget ( centralWidget );
        mainLayout = new QHBoxLayout ( centralWidget );
        setMainLayout ( );
        centralWidget -> show ( );
    }
