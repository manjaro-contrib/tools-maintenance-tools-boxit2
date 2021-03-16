/*
 *  BoxIt - Manjaro Linux Repository Management Software
 *  Roland Singer <roland@manjaro.org>
 *
 *  Copyright (C) 2007 Manjaro Linux
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef DBUSSERVER_H
#define DBUSSERVER_H

#include <string>
#include <simppl/skeleton.h>
#include <simppl/interface.h>

INTERFACE(BoxItKeyringService) 
{
    Property<std::string> hostname;
    Property<std::string> username;
    Property<std::string> password;
};

class DBusServer : public simppl::dbus::Skeleton<BoxItKeyringService>
{

public:
    DBusServer();

public slots:
    bool setHost(const QString uniqueBuildHash, const QString host);
    bool setUserLogin(const QString uniqueBuildHash, const QString username, const QString passwordHash);

    QString getHost(const QString uniqueBuildHash);
    QStringList getUserLogin(const QString uniqueBuildHash);

private:
    QTimer timer;
    SimpleCrypt crypto;
    QMutex mutex;
    QString encryptedUsername, encryptedPassword, encryptedHost;

private slots:
    void timeout();

};

#endif // DBUSSERVER_H
