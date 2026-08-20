namespace TriviaClient
{
    partial class GameForm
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
            this.lblQuestion = new System.Windows.Forms.Label();
            this.btnAnswer0 = new System.Windows.Forms.Button();
            this.btnAnswer1 = new System.Windows.Forms.Button();
            this.btnAnswer2 = new System.Windows.Forms.Button();
            this.btnAnswer3 = new System.Windows.Forms.Button();
            this.lblTimer = new System.Windows.Forms.Label();
            this.lblQuestionsLeft = new System.Windows.Forms.Label();
            this.lblCorrectAnswers = new System.Windows.Forms.Label();
            this.SuspendLayout();
            // 
            // lblQuestion
            // 
            this.lblQuestion.AutoSize = true;
            this.lblQuestion.Location = new System.Drawing.Point(67, 24);
            this.lblQuestion.Name = "lblQuestion";
            this.lblQuestion.Size = new System.Drawing.Size(69, 16);
            this.lblQuestion.TabIndex = 0;
            this.lblQuestion.Text = "Question...";
            // 
            // btnAnswer0
            // 
            this.btnAnswer0.Location = new System.Drawing.Point(70, 128);
            this.btnAnswer0.Name = "btnAnswer0";
            this.btnAnswer0.Size = new System.Drawing.Size(75, 23);
            this.btnAnswer0.TabIndex = 1;
            this.btnAnswer0.Text = "Answer 1";
            this.btnAnswer0.UseVisualStyleBackColor = true;
            this.btnAnswer0.Click += new System.EventHandler(this.btnAnswer0_Click);
            // 
            // btnAnswer1
            // 
            this.btnAnswer1.Location = new System.Drawing.Point(234, 127);
            this.btnAnswer1.Name = "btnAnswer1";
            this.btnAnswer1.Size = new System.Drawing.Size(75, 23);
            this.btnAnswer1.TabIndex = 2;
            this.btnAnswer1.Text = "Answer 2";
            this.btnAnswer1.UseVisualStyleBackColor = true;
            this.btnAnswer1.Click += new System.EventHandler(this.btnAnswer1_Click);
            // 
            // btnAnswer2
            // 
            this.btnAnswer2.Location = new System.Drawing.Point(70, 219);
            this.btnAnswer2.Name = "btnAnswer2";
            this.btnAnswer2.Size = new System.Drawing.Size(75, 23);
            this.btnAnswer2.TabIndex = 3;
            this.btnAnswer2.Text = "Answer 3";
            this.btnAnswer2.UseVisualStyleBackColor = true;
            this.btnAnswer2.Click += new System.EventHandler(this.btnAnswer2_Click);
            // 
            // btnAnswer3
            // 
            this.btnAnswer3.Location = new System.Drawing.Point(234, 218);
            this.btnAnswer3.Name = "btnAnswer3";
            this.btnAnswer3.Size = new System.Drawing.Size(75, 23);
            this.btnAnswer3.TabIndex = 4;
            this.btnAnswer3.Text = "Answer 4";
            this.btnAnswer3.UseVisualStyleBackColor = true;
            this.btnAnswer3.Click += new System.EventHandler(this.btnAnswer3_Click);
            // 
            // lblTimer
            // 
            this.lblTimer.AutoSize = true;
            this.lblTimer.Location = new System.Drawing.Point(643, 51);
            this.lblTimer.Name = "lblTimer";
            this.lblTimer.Size = new System.Drawing.Size(48, 16);
            this.lblTimer.TabIndex = 5;
            this.lblTimer.Text = "Time: -";
            // 
            // lblQuestionsLeft
            // 
            this.lblQuestionsLeft.AutoSize = true;
            this.lblQuestionsLeft.Location = new System.Drawing.Point(70, 337);
            this.lblQuestionsLeft.Name = "lblQuestionsLeft";
            this.lblQuestionsLeft.Size = new System.Drawing.Size(97, 16);
            this.lblQuestionsLeft.TabIndex = 6;
            this.lblQuestionsLeft.Text = "Questions left: -";
            // 
            // lblCorrectAnswers
            // 
            this.lblCorrectAnswers.AutoSize = true;
            this.lblCorrectAnswers.Location = new System.Drawing.Point(234, 337);
            this.lblCorrectAnswers.Name = "lblCorrectAnswers";
            this.lblCorrectAnswers.Size = new System.Drawing.Size(63, 16);
            this.lblCorrectAnswers.TabIndex = 7;
            this.lblCorrectAnswers.Text = "Correct: 0";
            // 
            // GameForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(800, 450);
            this.Controls.Add(this.lblCorrectAnswers);
            this.Controls.Add(this.lblQuestionsLeft);
            this.Controls.Add(this.lblTimer);
            this.Controls.Add(this.btnAnswer3);
            this.Controls.Add(this.btnAnswer2);
            this.Controls.Add(this.btnAnswer1);
            this.Controls.Add(this.btnAnswer0);
            this.Controls.Add(this.lblQuestion);
            this.Name = "GameForm";
            this.Text = "GameForm";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Label lblQuestion;
        private System.Windows.Forms.Button btnAnswer0;
        private System.Windows.Forms.Button btnAnswer1;
        private System.Windows.Forms.Button btnAnswer2;
        private System.Windows.Forms.Button btnAnswer3;
        private System.Windows.Forms.Label lblTimer;
        private System.Windows.Forms.Label lblQuestionsLeft;
        private System.Windows.Forms.Label lblCorrectAnswers;
    }
}