using System;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class HighScoresForm : Form
    {
        private Communicator _communicator;

        public HighScoresForm(Communicator communicator)
        {
            InitializeComponent();
            _communicator = communicator;
            this.Shown += HighScoresForm_Shown; // Shown ולא constructor
        }

        private void HighScoresForm_Shown(object sender, EventArgs e)
        {
            try
            {
                byte[] request = new byte[] { 110, 0, 0, 0, 0 };
                _communicator.SendRequest(request);
                byte[] response = _communicator.ReceiveResponse();
                var scores = Deserializer.DeserializeHighScores(response);

                lstHighScores.Items.Clear();
                if (scores.highScores != null && scores.highScores.Count > 0)
                    foreach (string s in scores.highScores)
                        lstHighScores.Items.Add(s);
                else
                    lstHighScores.Items.Add("No High Scores available.");
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void btnBack_Click(object sender, EventArgs e) => this.Close();
        private void lstHighScores_SelectedIndexChanged(object sender, EventArgs e) { }
    }
}