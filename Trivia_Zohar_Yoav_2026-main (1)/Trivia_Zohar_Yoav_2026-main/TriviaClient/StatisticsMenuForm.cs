using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class StatisticsMenuForm : Form
    {
        private Communicator _communicator;
        public StatisticsMenuForm(Communicator communicator)
        {
            InitializeComponent();
            this._communicator = communicator;
        }

        private void btnPersonalStats_Click(object sender, EventArgs e)
        {
            this.Hide(); 
            PersonalStatsForm form = new PersonalStatsForm(this._communicator);
            form.ShowDialog();
            this.Show();
        }

        private void btnHighScore_Click(object sender, EventArgs e)
        {
            this.Hide(); 
            HighScoresForm statsForm = new HighScoresForm(_communicator);
            statsForm.ShowDialog();
            this.Show();
        }

        private void button1_Click(object sender, EventArgs e)
        {
            this.Close();   
        }
    }
}
