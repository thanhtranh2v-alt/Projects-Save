namespace WindowsFormsApp2
{
    partial class Form1
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.btnSoThichCuaBan = new System.Windows.Forms.Button();
            this.radTheThao = new System.Windows.Forms.RadioButton();
            this.radNgheNhac = new System.Windows.Forms.RadioButton();
            this.radXemPhim = new System.Windows.Forms.RadioButton();
            this.radChoiGame = new System.Windows.Forms.RadioButton();
            this.label1 = new System.Windows.Forms.Label();
            this.groupBox1.SuspendLayout();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
            this.groupBox1.Controls.Add(this.btnSoThichCuaBan);
            this.groupBox1.Controls.Add(this.radTheThao);
            this.groupBox1.Controls.Add(this.radNgheNhac);
            this.groupBox1.Controls.Add(this.radXemPhim);
            this.groupBox1.Controls.Add(this.radChoiGame);
            this.groupBox1.Controls.Add(this.label1);
            this.groupBox1.Location = new System.Drawing.Point(508, 85);
            this.groupBox1.Margin = new System.Windows.Forms.Padding(6);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Padding = new System.Windows.Forms.Padding(6);
            this.groupBox1.Size = new System.Drawing.Size(372, 505);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            // 
            // btnSoThichCuaBan
            // 
            this.btnSoThichCuaBan.Location = new System.Drawing.Point(70, 442);
            this.btnSoThichCuaBan.Name = "btnSoThichCuaBan";
            this.btnSoThichCuaBan.Size = new System.Drawing.Size(220, 45);
            this.btnSoThichCuaBan.TabIndex = 5;
            this.btnSoThichCuaBan.Text = "Sở Thích Của Bạn";
            this.btnSoThichCuaBan.UseVisualStyleBackColor = true;
            this.btnSoThichCuaBan.Click += new System.EventHandler(this.btnSoThichCuaBan_Click);
            // 
            // radTheThao
            // 
            this.radTheThao.AutoSize = true;
            this.radTheThao.Location = new System.Drawing.Point(52, 360);
            this.radTheThao.Name = "radTheThao";
            this.radTheThao.Size = new System.Drawing.Size(122, 29);
            this.radTheThao.TabIndex = 4;
            this.radTheThao.TabStop = true;
            this.radTheThao.Text = "Thể Thao\r\n";
            this.radTheThao.UseVisualStyleBackColor = true;
            // 
            // radNgheNhac
            // 
            this.radNgheNhac.AutoSize = true;
            this.radNgheNhac.BackgroundImageLayout = System.Windows.Forms.ImageLayout.None;
            this.radNgheNhac.Location = new System.Drawing.Point(52, 278);
            this.radNgheNhac.Name = "radNgheNhac";
            this.radNgheNhac.Size = new System.Drawing.Size(137, 29);
            this.radNgheNhac.TabIndex = 3;
            this.radNgheNhac.Text = "Nghe Nhạc";
            this.radNgheNhac.UseVisualStyleBackColor = true;
            this.radNgheNhac.Click += new System.EventHandler(this.btnNgheNhac_Click);
            // 
            // radXemPhim
            // 
            this.radXemPhim.AutoSize = true;
            this.radXemPhim.Location = new System.Drawing.Point(52, 196);
            this.radXemPhim.Name = "radXemPhim";
            this.radXemPhim.Size = new System.Drawing.Size(127, 29);
            this.radXemPhim.TabIndex = 2;
            this.radXemPhim.TabStop = true;
            this.radXemPhim.Text = "Xem Phim";
            this.radXemPhim.UseVisualStyleBackColor = true;
            this.radXemPhim.Click += new System.EventHandler(this.btnXemPhim_Click);
            // 
            // radChoiGame
            // 
            this.radChoiGame.AutoSize = true;
            this.radChoiGame.Checked = true;
            this.radChoiGame.Location = new System.Drawing.Point(52, 113);
            this.radChoiGame.Name = "radChoiGame";
            this.radChoiGame.Size = new System.Drawing.Size(137, 29);
            this.radChoiGame.TabIndex = 1;
            this.radChoiGame.TabStop = true;
            this.radChoiGame.Text = "Chơi Game";
            this.radChoiGame.UseVisualStyleBackColor = true;
            this.radChoiGame.Click += new System.EventHandler(this.btnChoiGame_Click);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(104, 44);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(186, 25);
            this.label1.TabIndex = 0;
            this.label1.Text = "Sở Thích Của Bạn";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(12F, 25F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1600, 865);
            this.Controls.Add(this.groupBox1);
            this.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.Margin = new System.Windows.Forms.Padding(6);
            this.Name = "Form1";
            this.Text = "Form1";
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.RadioButton radTheThao;
        private System.Windows.Forms.RadioButton radNgheNhac;
        private System.Windows.Forms.RadioButton radXemPhim;
        private System.Windows.Forms.RadioButton radChoiGame;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Button btnSoThichCuaBan;
    }
}

