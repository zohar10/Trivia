    using System;
    using System.Windows.Forms;

    namespace TriviaClient
    {
        public partial class Form1 : Form
        {
            private Communicator _communicator;

            /// Constructor: Initializes the form components and the Communicator instance.
            /// Input: None.
            /// Output: None.
            public Form1()
            {
                InitializeComponent();
                _communicator = new Communicator();
            }

            /// Event handler triggered immediately when the form loads/opens.
            /// Attempts to connect to the backend server. If connection fails, closes the application.
            /// Input: object sender, EventArgs e - Auto-generated Form parameters.
            /// Output: None. Shows a MessageBox dialog and exits the app on error.
            private void Form1_Load(object sender, EventArgs e)
            {
                try
                {
                    _communicator.Connect();
                }
                catch (Exception ex)
                {
                    MessageBox.Show(ex.Message, "Error Connecting", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    Application.Exit();
                }
            }

            /// <summary>
            /// Event handler triggered when the Login button is clicked.
            /// Gathers input, serializes it, sends it to the server, and handles the server's response.
            /// Input: object sender, EventArgs e - Auto-generated Button parameters.
            /// Output: None. Shows a MessageBox with the operation result.
            /// </summary>
            private void btnLogin_Click(object sender, EventArgs e)
            {
                string username = txtUsername.Text;
                string password = txtPassword.Text;

                if (string.IsNullOrEmpty(username) || string.IsNullOrEmpty(password))
                {
                    MessageBox.Show("Please enter both username and password.", "Missing Info", MessageBoxButtons.OK, MessageBoxIcon.Warning);
                    return;
                }

                try
                {
                    byte[] requestPacket = Serializer.SerializeLogin(username, password);
                    _communicator.SendRequest(requestPacket);
                    byte[] responsePacket = _communicator.ReceiveResponse();
                    int status = Deserializer.DeserializeLogin(responsePacket);
                    if (status == 1)
                    {
                        MessageBox.Show("User logged in successfully!", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                        MainMenuForm mainMenu = new MainMenuForm(_communicator);
                        this.Hide(); 
                        mainMenu.ShowDialog(); 
                        this.Close();
                    }
                    else
                    {
                        MessageBox.Show("Login failed! Invalid username or password, or user is already connected.", "Login Failed", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    }
                }
                catch (Exception ex)
                {
                    MessageBox.Show("Communication error: " + ex.Message, "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
            }

            /// Event handler triggered when the Sign Up redirect button is clicked.
            /// Disconnects current connection, opens signup, and reconnects when returning.
            /// Input: object sender, EventArgs e - Auto-generated parameters.
            /// Output: None.
            private void btnSignUpRedirect_Click(object sender, EventArgs e)
            {
                SignupForm signupWindow = new SignupForm(_communicator);
                this.Hide();
                signupWindow.ShowDialog();
                try
                {
                    _communicator.Connect();
                    this.Show(); 
                }
                catch (Exception ex)
                {
                    MessageBox.Show("Failed to reconnect to server: " + ex.Message, "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    Application.Exit();
                }
            }
        }
    }