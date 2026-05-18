#include <stdlib.h>
#include <iostream>
#include <jdbc/mysql_connection.h>
#include <jdbc/cppconn/driver.h>
#include <jdbc/cppconn/exception.h>
#include <jdbc/cppconn/resultset.h>
#include <jdbc/cppconn/statement.h>
#include <jdbc/cppconn/prepared_statement.h>

using namespace std;

int main()
{
    cout << "Let's have MySQL count from 10 to 1..." << endl;

    try {
        sql::Driver *driver;
        sql::Connection *con;
        sql::Statement *stmt;
        sql::ResultSet *res;

        driver = get_driver_instance();
        con = driver->connect("tcp://192.168.200.128:3306", "root", "111111");
        con->setSchema("1_chatting");

        stmt = con->createStatement();
        stmt->execute("SELECT user_id FROM user_account");

        /* Fetch in reverse = descending order! */
        res = stmt->getResultSet();
        while (res->next()) {
            cout << "\t... MySQL counts: " << res->getString("user_id") << endl;
        }
        delete res;
        delete stmt;
        delete con;

    }
    catch (sql::SQLException &e) {
        cout << "error" << std::endl;
    }
    return 0;
}