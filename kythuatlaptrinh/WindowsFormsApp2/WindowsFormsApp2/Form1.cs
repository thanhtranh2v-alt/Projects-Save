using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace WindowsFormsApp2
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
        }

        private void btnSoThichCuaBan_Click(object sender, EventArgs e)
        {
            string thongBao = "";

            if (radChoiGame.Checked)
            {
                thongBao = "Sở thích của bạn là: Chơi Game";
            }
            else if (radNgheNhac.Checked)
            {
                thongBao = "Sở thích của bạn là: Nghe Nhạc";
            }
            else if (radXemPhim.Checked)
            {
                thongBao = "Sở thích của bạn là: Xem Phim";
            }
            else if (radTheThao.Checked)
            {
                thongBao = "Sở thích của bạn là: Thể Thao";
            }
            else
            {
                thongBao = "Bạn chưa chọn sở thích nào hết!";
            }

            MessageBox.Show(thongBao, "Thông báo sở thích", MessageBoxButtons.OK, MessageBoxIcon.Information);
        }

        private void btnChoiGame_Click(object sender, EventArgs e)
        {

        }

        private void btnXemPhim_Click(object sender, EventArgs e)
        {

        }

        private void btnNgheNhac_Click(object sender, EventArgs e)
        {

        }

        private void btnTheThao_Click(object sender, EventArgs e)
        {

        }

        private void labelSoThich_Click(object sender, EventArgs e)
        {

        }
    }
}
