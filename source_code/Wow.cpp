//
// Created by JokerChau on 2026/12/20.
//

#include "Wow.h"
#include "WidgetUtils.h"
#include "COnfigureController.h"
#include <QMessageBox>
#include <QPushButton>

void
    Wow::setRect ( )
    {
        WidgetUtils::initProgramRects ( );
        WidgetUtils::setNeededRect ( 800 , 600 , 2 , this , "mainWindow" );
    }

void
    Wow::setMainLayout ( )
    {
        try
            {
                currentModule = ConfigureController::loadCurrentModuleName ( "data/configure" );
            }
        catch ( const std::runtime_error & e )
            {
                QMessageBox::warning ( this , "警告" , e . what ( ) );
            }

        setSideArea ( );
        setMainArea ( );
    }

void
    Wow::setSideArea ( )
    {
        mainLayout -> addWidget ( sidebarScroll , 1 );
        sidebarScroll -> setWidgetResizable ( true );
        sidebarScroll -> setWidget ( sidebarWidget );
        sidebarWidget -> setLayout ( sidebarLayout );

        QPushButton * recoverButton = new QPushButton ( tr ( "恢复" ) );
        sidebarLayout -> addWidget ( recoverButton , 1 );
        connect
                (
                 recoverButton ,
                 & QPushButton::clicked ,
                 this ,
                 []
                     {
                         ConfigureController::recoverConfigure ( "data/configure" );
                     }
                );
    }

void
    Wow::setMainArea ( )
    {
        mainLayout -> addWidget ( mainAreaScroll , 6 );
        mainAreaScroll -> setWidgetResizable ( true );
        mainAreaScroll -> setWidget ( mainAreaWidget );
        mainAreaWidget -> setLayout ( mainAreaLayout );
        renderModule ( );
    }

void
    Wow::renderModule ( )
    {
        std::function < void  ( ) > renderer = moduleRenderer [ currentModule ];
        renderer ( );
    }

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
