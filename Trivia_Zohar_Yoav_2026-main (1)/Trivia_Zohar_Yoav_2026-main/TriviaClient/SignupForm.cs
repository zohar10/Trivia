using System;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class SignupForm : Form
    {
        private Communicator _communicator;

        public SignupForm(Communicator communicator)
        {
            InitializeComponent();
            _communicator = communicator;
        }

        /// Event handler triggered when the signup form loads. Connects to the server.
        private void SignupForm_Load(object sender, EventArgs e)
        {
            try
            {
                _communicator.Connect();
            }
            catch (Exception ex)
            {
                MessageBox.Show("Signup cannot connect to server: " + ex.Message, "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                this.Close();
            }
        }


        /// Event handler triggered when the Register/Submit button is clicked.
        /// Validates, serializes data, sends a signup request, and handles the server's response.
        /// Input: object sender, EventArgs e - Auto-generated Button parameters.
        /// Output: None. Shows a MessageBox dialog with the registration result.
        private void btnSubmitSignup_Click(object sender, EventArgs e)
        {
            string username = txtUsername.Text;
            string password = txtPassword.Text;
            string email = txtEmail.Text;

            if (string.IsNullOrEmpty(username) || string.IsNullOrEmpty(password) || string.IsNullOrEmpty(email))
            {
                MessageBox.Show("All fields are required.", "Missing Info", MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            try
            {
                byte[] requestBytes = Serializer.SerializeSignup(username, password, email);
                _communicator.SendRequest(requestBytes);

                byte[] responseBytes = _communicator.ReceiveResponse();
                int status = Deserializer.DeserializeSignup(responseBytes);

                if (status == 1)
                {
                    MessageBox.Show("Signed up successfully! You can now log in.", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                    this.Close();
                }
                else
                {
                    MessageBox.Show("Signup failed! Username might be taken.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message, "Communication Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        /// Event handler triggered when the Back button is clicked.
        /// Closes the current signup form and returns to the previous screen.
        /// Input: object sender, EventArgs e - Auto-generated Button parameters.
        /// Output: None.
        private void btnBack_Click(object sender, EventArgs e)
        {

            this.Close();
        }
    }
}