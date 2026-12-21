//
// Created by JokerChau on 2026/12/20.
//

#ifndef WOW_WOW_H
#define WOW_WOW_H

#include <QWidget>
#include <QMainWindow>
#include <QRect>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QString>
#include <QHash>
#include <functional>

class Wow : public QMainWindow
    {
            Q_OBJECT

        private:
            QRect rectNeeded;

            QWidget *     centralWidget;
            QHBoxLayout * mainLayout;

            QScrollArea * sidebarScroll;
            QWidget *     sidebarWidget;
            QVBoxLayout * sidebarLayout;

            QScrollArea * mainAreaScroll;
            QWidget *     mainAreaWidget;
            QVBoxLayout * mainAreaLayout;

            QString currentModule;

            const QHash < QString , std::function < void ( ) > > moduleRenderer = {
                        {
                            "clipboard" ,
                            [&]
                                {
                                    renderClipboard ( );
                                }
                        } ,
                    };

            void
                setRect ( );

            void
                setMainLayout ( );

            void
                setSideArea ( );

            void
                setMainArea ( );

            void
                renderModule ( );

            void
                renderClipboard ( );

        public:
            explicit
                Wow ( QWidget * parent = nullptr );
    };


#endif //WOW_WOW_H
