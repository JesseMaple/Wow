//
// Created by JokerChau on 2026/12/20.
//

#ifndef WOW_WOW_H
#define WOW_WOW_H

#include <QWidget>
#include <QMainWindow>
#include <QRect>
#include <QHBoxLayout>

class Wow : public QMainWindow
    {
            Q_OBJECT

        private:
            QRect rectNeeded;

            QWidget *     centralWidget;
            QHBoxLayout * mainLayout;

            void
                setRect ( );

            void
                setMainLayout ( );

        public:
            explicit
                Wow ( QWidget * parent = nullptr );
    };


#endif //WOW_WOW_H
