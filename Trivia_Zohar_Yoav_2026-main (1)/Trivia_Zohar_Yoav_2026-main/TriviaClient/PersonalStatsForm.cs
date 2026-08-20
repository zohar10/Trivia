using System;
using System.Drawing;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class PersonalStatsForm : Form
    {
        private ListBox lstStats;
        private Button btnBack;
        private Communicator _communicator;

        public PersonalStatsForm(Communicator communicator)
        {
            _communicator = communicator;
            this.Text = "Personal Statistics";
            this.Size = new Size(400, 400);

            lstStats = new ListBox { Location = new Point(50, 50), Size = new Size(300, 200) };
            btnBack = new Button { Text = "Back", Location = new Point(50, 270), Size = new Size(100, 30) };
            btnBack.Click += (s, e) => this.Close();
            this.Controls.Add(lstStats);
            this.Controls.Add(btnBack);

            this.Shown += PersonalStatsForm_Shown; // Shown ולא constructor
        }

        private void PersonalStatsForm_Shown(object sender, EventArgs e)
        {
            try
            {
                byte[] request = new byte[] { 109, 0, 0, 0, 0 };
                _communicator.SendRequest(request);
                byte[] response = _communicator.ReceiveResponse();
                var stats = Deserializer.DeserializePersonalStats(response);

                lstStats.Items.Clear();
                if (stats.statistics != null && stats.statistics.Count > 0)
                    foreach (string s in stats.statistics)
                        lstStats.Items.Add(s);
                else
                    lstStats.Items.Add("No data yet!");
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void button1_Click(object sender, EventArgs e)
        {
            this.Close();
        }
    }
}