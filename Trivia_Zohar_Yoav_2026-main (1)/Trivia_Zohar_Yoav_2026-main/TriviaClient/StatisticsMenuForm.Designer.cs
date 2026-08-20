namespace TriviaClient
{
    partial class StatisticsMenuForm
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
            this.btnPersonalStats = new System.Windows.Forms.Button();
            this.btnHighScore = new System.Windows.Forms.Button();
            this.button1 = new System.Windows.Forms.Button();
            this.SuspendLayout();
            // 
            // btnPersonalStats
            // 
            this.btnPersonalStats.Location = new System.Drawing.Point(126, 89);
            this.btnPersonalStats.Name = "btnPersonalStats";
            this.btnPersonalStats.Size = new System.Drawing.Size(140, 23);
            this.btnPersonalStats.TabIndex = 0;
            this.btnPersonalStats.Text = "Personal Statistics";
            this.btnPersonalStats.UseVisualStyleBackColor = true;
            this.btnPersonalStats.Click += new System.EventHandler(this.btnPersonalStats_Click);
            // 
            // btnHighScore
            // 
            this.btnHighScore.Location = new System.Drawing.Point(126, 154);
            this.btnHighScore.Name = "btnHighScore";
            this.btnHighScore.Size = new System.Drawing.Size(140, 23);
            this.btnHighScore.TabIndex = 1;
            this.btnHighScore.Text = "HighScore";
            this.btnHighScore.UseVisualStyleBackColor = true;
            this.btnHighScore.Click += new System.EventHandler(this.btnHighScore_Click);
            // 
            // button1
            // 
            this.button1.Location = new System.Drawing.Point(126, 237);
            this.button1.Name = "button1";
            this.button1.Size = new System.Drawing.Size(140, 23);
            this.button1.TabIndex = 2;
            this.button1.Text = "back";
            this.button1.UseVisualStyleBackColor = true;
            this.button1.Click += new System.EventHandler(this.button1_Click);
            // 
            // StatisticsMenuForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(800, 450);
            this.Controls.Add(this.button1);
            this.Controls.Add(this.btnHighScore);
            this.Controls.Add(this.btnPersonalStats);
            this.Name = "StatisticsMenuForm";
            this.Text = "StatisticsMenuForm";
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button btnPersonalStats;
        private System.Windows.Forms.Button btnHighScore;
        private System.Windows.Forms.Button button1;
    }
}