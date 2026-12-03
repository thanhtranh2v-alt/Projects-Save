using System;
using System.Collections.Generic;
using System.IO;
using WindowsFormsApp3;

internal class Program
{
    static void Main(string[] args)
    {
        Console.OutputEncoding =
        System.Text.Encoding.UTF8;

        Console.WriteLine("CHUONG TRINH DOC SQLITE");
        Console.WriteLine("======================");

        // Đường dẫn file SQLite trong bin\Debug
        string databasePath = Path.Combine(
        AppDomain.CurrentDomain.BaseDirectory, "1.db");

        if (!File.Exists(databasePath))
        {
            Console.WriteLine(
                "Khong tim thay file SQLite!");

            Console.ReadKey();
            return;
        }

        try
        {
            // Tạo kết nối
            DatabaseConnection connection =
                new DatabaseConnection(databasePath);

            // Tạo đối tượng quản lý Database
            DatabaseManager manager =
                new DatabaseManager(connection);

            // Đối tượng hiển thị
            DisplayManager display =
                new DisplayManager();

            // Lấy danh sách bảng
            List<string> tables =
                manager.GetTables();

            if (tables.Count == 0)
            {
                Console.WriteLine(
                    "Database khong co bang nao.");
                return;
            }

            // Hiển thị danh sách bảng
            display.ShowTables(tables);

            // Cho phép người dùng chọn bảng
            Console.Write("\nChon so thu tu bang: ");

            int choice;

            if (!int.TryParse(
                Console.ReadLine(), out choice) ||
                choice < 1 || choice > tables.Count)
            {
                Console.WriteLine("Lua chon khong hop le!");
                return;
            }

            // Đọc dữ liệu bảng được chọn
            TableInfo table =
                manager.GetTableData(tables[choice - 1]);

            // Hiển thị dữ liệu
            display.ShowTable(table);
        }
        catch (Exception ex)
        {
            Console.WriteLine(
                "Loi: " + ex.Message);
        }

        Console.WriteLine("\nNhan phim bat ky de thoat...");
        Console.ReadKey();
    }
}