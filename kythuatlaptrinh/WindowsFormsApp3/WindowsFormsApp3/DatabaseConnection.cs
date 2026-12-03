using Microsoft.Data.Sqlite;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Data.SQLite;

namespace WindowsFormsApp3
{
    internal class DatabaseConnection
    {
    
            private string connectionString;

            public DatabaseConnection(string databasePath)
            {
                connectionString =
                    "Data Source=" + databasePath +
                    ";Version=3;";
            }

            public SQLiteConnection GetConnection()
            {
                return new SQLiteConnection(connectionString);
            }
        }
    }
