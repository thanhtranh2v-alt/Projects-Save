using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace WindowsFormsApp3
{
    public class TableInfo
    {
        public string TableName { get; set; }

        public List<string> Columns { get; set; }

        public List<List<string>> Rows { get; set; }

        public TableInfo()
        {
            Columns = new List<string>();
            Rows = new List<List<string>>();
        }
    }
}
