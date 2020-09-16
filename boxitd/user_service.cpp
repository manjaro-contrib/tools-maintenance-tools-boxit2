#include "user_service.h"
#include "global.h"
#include <SQLiteCpp/Transaction.h>
#include <iostream>
user_service::user_service()
{

}

bool user_service::add_user(const std::string &name, const std::string &password)
{
    try{
        SQLite::Transaction transaction(Global::s_db);

        SQLite::Statement query(Global::s_db, "INSERT INTO users VALUES (?,?)");

        query.bind(1, name);
        query.bind(2, password);


        bool result = query.exec()==1;

        transaction.commit();
        return result;
    } catch(SQLite::Exception e){
        std::cout<<"SQL Error: "<<e.what()<<"\n";
        return false;
    }
}

bool user_service::remove_user(const std::string &name)
{
    try{
        SQLite::Transaction transaction(Global::s_db);

        SQLite::Statement query(Global::s_db, "DELETE FROM users WHERE name = ?");

        query.bind(1, name);

        bool result = query.exec()==1;

        transaction.commit();
        return result;
    } catch(SQLite::Exception e){
        std::cout<<"SQL Error: "<<e.what()<<"\n";
        return false;
    }
}

user user_service::get_user(const std::string &name)
{
    SQLite::Statement query(Global::s_db, "SELECT * FROM users WHERE name = ?");

    query.bind(1, name);
    user usr;

    if(query.executeStep()){

        usr.name =  query.getColumn(0).getString();
        usr.password = query.getColumn(1).getString();
    }
    return usr;
}
