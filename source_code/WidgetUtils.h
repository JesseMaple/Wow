//
// Created by JokerChau on 2026/12/20.
//

#ifndef WOW_WIDGETUTILS_H
#define WOW_WIDGETUTILS_H

#include <QRect>
#include <QHash>
#include <QWidget>

class WidgetUtils
    {
        private:
            static QHash < QString , QRect > globalRects;

        public:
            static void
                initProgramRects ( );

            static void
                addRect ( const QString & rectName , const QRect & rect );

            static QRect
                computeNeededRect ( int w , int h , int divisor );

            static void
                setNeededRect ( int w , int h , int divisor , QWidget * widget , const QString & rectName );
    };


#endif //WOW_WIDGETUTILS_H
