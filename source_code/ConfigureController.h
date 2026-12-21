//
// Created by JokerChau on 2026/12/21.
//

#ifndef WOW_CONFIGURECONTROLLER_H
#define WOW_CONFIGURECONTROLLER_H

#include <QString>


class ConfigureController
    {
        public:
            static QString
                loadCurrentModuleName ( QString filepath );

            static void
                recoverConfigure ( QString filepath );
    };


#endif //WOW_CONFIGURECONTROLLER_H
