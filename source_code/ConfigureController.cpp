//
// Created by JokerChau on 2026/12/21.
//

#include "ConfigureController.h"
#include <QFile>
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>

QString
    ConfigureController::loadCurrentModuleName ( QString filepath )
    {
        QString realPath = filepath + ".json";
        QFile   file ( realPath );
        if ( ! file . open ( QIODevice::ReadOnly ) )
            {
                throw std::runtime_error ( "cannot open configure file" + realPath . toStdString ( ) );
            }

        QJsonParseError jsonError;
        QJsonDocument   doc = QJsonDocument::fromJson ( file . readAll ( ) , & jsonError );
        if ( jsonError . error != QJsonParseError::NoError )
            {
                // JSON 格式错误，err.errorString() 看原因
                throw std::runtime_error ( "parse error" + jsonError . errorString ( ) . toStdString ( ) );
            }

        QJsonObject obj = doc . object ( );
        return obj . value ( "currentModule" ) . toString ( );
    }

void
    ConfigureController::recoverConfigure ( QString filepath )
    {
        QString realPath = filepath + ".json";
    }
