using Microsoft.Data.Sqlite;
using System.Data.SQLite;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace WindowsFormsApp3
{
    public class DatabaseManager
    {
        private DatabaseConnection dbConnection;

        public DatabaseManager(DatabaseConnection connection)
        {
            dbConnection = connection;
        }

        // Lấy danh sách bảng
        public List<string> GetTables()
        {
            List<string> tables = new List<string>();

            using (SQLiteConnection conn =
                dbConnection.GetConnection())
            {
                conn.Open();

                string sql =
                    System.Data.SQLite.sqlite_master
                    "WHERE type='table' " +
                    "AND name NOT LIKE 'sqlite_%'";

                using (SQLiteCommand cmd =
                    new SQLiteCommand(sql, conn))
                {
                    using (SQLiteDataReader reader =
                        cmd.ExecuteReader())
                    {
                        while (reader.Read())
                        {
                            tables.Add(reader["name"].ToString());
                        }
                    }
                }
            }

            return tables;
        }

        // Đọc dữ liệu của một bảng
        public TableInfo GetTableData(string tableName)
        {
            TableInfo table = new TableInfo();

            table.TableName = tableName;

            using (SQLiteConnection conn =
                dbConnection.GetConnection())
            {
                conn.Open();

                // Đọc tên cột
                string sql =
                    "SELECT * FROM \"" +
                    tableName.Replace("\"", "\"\"") +
                    "\" LIMIT 0";

                using (SQLiteCommand cmd =
                    new SQLiteCommand(sql, conn))
                {
                    using (SQLiteDataReader reader =
                        cmd.ExecuteReader())
                    {
                        for (int i = 0; i < reader.FieldCount; i++)
                        {
                            table.Columns.Add(
                                reader.GetName(i));
                        }
                    }
                }

                // Đọc dữ liệu
                sql =
                    "SELECT * FROM \"" +
                    tableName.Replace("\"", "\"\"") +
                    "\"";

                using (SQLiteCommand cmd =
                    new SQLiteCommand(sql, conn))
                {
                    using (SQLiteDataReader reader =
                        cmd.ExecuteReader())
                    {
                        while (reader.Read())
                        {
                            List<string> row =
                                new List<string>();

                            for (int i = 0; i < reader.FieldCount; i++)
                            {
                                if (reader.IsDBNull(i))
                                    row.Add("NULL");
                                else
                                    row.Add(reader[i].ToString());
                            }

                            table.Rows.Add(row);
                        }
                    }
                }
            }

            return table;
        }
    }
}
