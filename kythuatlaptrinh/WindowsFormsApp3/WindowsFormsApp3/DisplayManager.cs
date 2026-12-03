using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace WindowsFormsApp3
{
    public class DisplayManager
    {
        // Hiển thị danh sách bảng
        public void ShowTables(List<string> tables)
        {
            Console.WriteLine("\nDANH SACH CAC BANG SQLITE");
            Console.WriteLine("==========================");

            for (int i = 0; i < tables.Count; i++)
            {
                Console.WriteLine(
                    (i + 1) + ". " + tables[i]);
            }
        }

        // Hiển thị dữ liệu bảng
        public void ShowTable(TableInfo table)
        {
            Console.WriteLine("\nBANG: " + table.TableName);
            Console.WriteLine("--------------------------------");

            foreach (string column in table.Columns)
            {
                Console.Write("{0,-20}", column);
            }

            Console.WriteLine();

            Console.WriteLine(
                new string('-', table.Columns.Count * 20));

            foreach (List<string> row in table.Rows)
            {
                foreach (string value in row)
                {
                    Console.Write("{0,-20}",
                        value.Length > 18
                        ? value.Substring(0, 18)
                        : value);
                }

                Console.WriteLine();
            }

            Console.WriteLine("\nTong so dong: " +
                table.Rows.Count);
        }
    }
}