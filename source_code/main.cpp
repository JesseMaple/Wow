#include <QApplication>
#include "Wow.h"

int
main ( int argc , char * argv [ ] )
    {
        QApplication app ( argc , argv );
        Wow          mainWindow;
        mainWindow . show ( );
        return QApplication::exec ( );
    }
