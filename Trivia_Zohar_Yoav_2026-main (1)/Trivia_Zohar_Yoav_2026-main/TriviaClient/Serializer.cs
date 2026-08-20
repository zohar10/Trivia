using System;
using System.Text;

namespace TriviaClient
{
    public class Serializer
    {
        private const byte LoginCode = 1;
        private const byte SignupCode = 2; 

        /// Serializes the login credentials into a protocol-compliant byte array.
        /// Input: string username, string password.
        /// Output: byte[] - The formatted binary packet.
        public static byte[] SerializeLogin(string username, string password)
        {
            string jsonBody = "{\"username\":\"" + username + "\",\"password\":\"" + password + "\"}";
            return CreatePacket(LoginCode, jsonBody);
        }

        /// Serializes the signup details into a protocol-compliant byte array.
        /// Input: string username, string password, string email.
        /// Output: byte[] - The formatted binary packet.
        public static byte[] SerializeSignup(string username, string password, string email)
        {
            string jsonBody = "{\"username\":\"" + username + "\",\"password\":\"" + password + "\",\"email\":\"" + email + "\"}";
            return CreatePacket(SignupCode, jsonBody);
        }

        /// Helper method to create a unified packet: [1 Byte Code][4 Bytes Length][JSON Data]
        private static byte[] CreatePacket(byte code, string jsonBody)
        {
            byte[] jsonBytes = Encoding.UTF8.GetBytes(jsonBody);
            int dataLength = jsonBytes.Length;

            byte[] packet = new byte[1 + 4 + dataLength];
            packet[0] = code;

            byte[] lengthBytes = BitConverter.GetBytes(dataLength);
            if (BitConverter.IsLittleEndian)
            {
                Array.Reverse(lengthBytes);
            }

            Array.Copy(lengthBytes, 0, packet, 1, 4);
            Array.Copy(jsonBytes, 0, packet, 5, dataLength);

            return packet;
        }
        public static byte[] SerializeCreateRoom(string roomName, int maxUsers, int questionCount, int answerTimeout)
        {
            string json = "{\"roomName\":\"" + roomName + "\",\"maxUsers\":" + maxUsers +
                          ",\"questionCount\":" + questionCount + ",\"answerTimeout\":" + answerTimeout + "}";
            return CreatePacket(105, json);
        }

        public static byte[] SerializeGetRooms()
        {
            return CreatePacket(106, "{}");
        }

        public static byte[] SerializeJoinRoom(int roomId)
        {
            return CreatePacket(107, "{\"roomId\":" + roomId + "}");
        }

        public static byte[] SerializeGetPlayersInRoom(int roomId)
        {
            return CreatePacket(108, "{\"roomId\":" + roomId + "}");
        }

        public static byte[] SerializeLogout()
        {
            return CreatePacket(101, "{}");
        }
        public static byte[] SerializeGetQuestion()
        {
            return CreatePacket(116, "{}");
        }

        public static byte[] SerializeSubmitAnswer(int answerId)
        {
            return CreatePacket(117, "{\"answerId\":" + answerId + "}");
        }

        public static byte[] SerializeGetGameResults()
        {
            return CreatePacket(118, "{}");
        }
        public static byte[] SerializeGetRoomState()
        {
            return CreatePacket(114, "{}");
        }

        public static byte[] SerializeLeaveRoom()
        {
            return CreatePacket(113, "{}");
        }

        public static byte[] SerializeCloseRoom()
        {
            return CreatePacket(111, "{}");
        }

        public static byte[] SerializeStartGame()
        {
            return CreatePacket(112, "{}");
        }

        public static byte[] SerializeLeaveGame()
        {
            return CreatePacket(115, "{}");
        }
    }
}