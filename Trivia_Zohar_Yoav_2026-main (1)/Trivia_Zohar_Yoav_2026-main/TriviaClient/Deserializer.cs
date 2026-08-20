using System;
using System.Collections.Generic;
using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;

namespace TriviaClient
{
    public class Deserializer
    {
        public struct StatsResponse
        {
            [JsonPropertyName("statistics")] 
            public List<string> statistics { get; set; }

            [JsonPropertyName("status")]
            public int status { get; set; }
        }

        public struct HighScoresResponse
        {
            [JsonPropertyName("HighScores")]
            public List<string> highScores { get; set; }

            [JsonPropertyName("status")]
            public int status { get; set; }
        }

        public struct PersonalStatsResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("statistics")]
            public List<string> statistics { get; set; }
        }
        public struct GetRoomsResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("Rooms")]
            public List<string> rooms { get; set; }

            [JsonPropertyName("RoomIds")]
            public List<int> roomIds { get; set; }
        }


        /// Function: DeserializeLogin
        /// Description: Deserializes the raw response bytes from the server into a login status.
        /// Input: byte[] responseBytes
        /// Output: int (1 for success, 0 for failure)
        public static int DeserializeLogin(byte[] responseBytes)
        {
            return ParseStatus(responseBytes);
        }

        /// Function: DeserializeSignup
        /// Description: Deserializes the raw response bytes from the server into a signup status.
        /// Input: byte[] responseBytes
        /// Output: int (1 for success, 0 for failure)
        public static int DeserializeSignup(byte[] responseBytes)
        {
            return ParseStatus(responseBytes);
        }

        /// Function: DeserializeStats
        /// Description: Deserializes the raw response bytes into a StatsResponse structure.
        /// Input: byte[] responseBytes
        /// Output: StatsResponse (containing status and statistics list)
        public static StatsResponse DeserializeStats(byte[] responseBytes)
        {
            string jsonString = ExtractJsonString(responseBytes);
            try
            {
                return JsonSerializer.Deserialize<StatsResponse>(jsonString);
            }
            catch
            {
                return new StatsResponse { status = 0, statistics = new List<string>() };
            }
        }

        /// Function: DeserializeHighScores
        /// Description: Deserializes the raw response bytes into a HighScoresResponse structure.
        /// Input: byte[] responseBytes
        /// Output: HighScoresResponse (containing status and high scores list)

        public static HighScoresResponse DeserializeHighScores(byte[] responseBytes)
        {
            string jsonString = ExtractJsonString(responseBytes);
            try
            {
                return JsonSerializer.Deserialize<HighScoresResponse>(jsonString);
            }
            catch (Exception ex)
            {
                throw new Exception("JSON Deserialization failed! Content: " + jsonString + " Error: " + ex.Message);
            }
        }

        private static int ParseStatus(byte[] responseBytes)
        {
            string jsonString = ExtractJsonString(responseBytes);
            if (string.IsNullOrEmpty(jsonString)) return 0;

            try
            {
                StatsResponse res = JsonSerializer.Deserialize<StatsResponse>(jsonString);
                return res.status;
            }
            catch
            {
                return 0;
            }
        }

        public static string ExtractJsonString(byte[] responseBytes)
        {
            if (responseBytes == null || responseBytes.Length < 5)
            {
                return string.Empty;
            }

            byte[] lengthBytes = new byte[4];
            Array.Copy(responseBytes, 1, lengthBytes, 0, 4);
            if (BitConverter.IsLittleEndian)
            {
                Array.Reverse(lengthBytes);
            }
            uint jsonLength = BitConverter.ToUInt32(lengthBytes, 0);

            if (responseBytes.Length < 5 + jsonLength)
            {
                return string.Empty;
            }

            return Encoding.UTF8.GetString(responseBytes, 5, (int)jsonLength);
        }
        public static PersonalStatsResponse DeserializePersonalStats(byte[] responseBytes)
        {
            string jsonString = ExtractJsonString(responseBytes);
            int firstBrace = jsonString.IndexOf('{');
            if (firstBrace == -1)
                throw new Exception("Invalid JSON: No '{' found. Content: " + jsonString);
            string cleanJson = jsonString.Substring(firstBrace);
            cleanJson = cleanJson.TrimEnd('\0', ' ', '\r', '\n');
            return JsonSerializer.Deserialize<PersonalStatsResponse>(cleanJson);
        }
        public struct GetPlayersInRoomResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("PlayersInRoom")]
            public List<string> players { get; set; }
        }

        public static int DeserializeStatus(byte[] responseBytes)
        {
            return ParseStatus(responseBytes);
        }

        public static GetRoomsResponse DeserializeGetRooms(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<GetRoomsResponse>(json); }
            catch { return new GetRoomsResponse { status = 0, rooms = new List<string>() }; }
        }

        public static GetPlayersInRoomResponse DeserializeGetPlayersInRoom(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<GetPlayersInRoomResponse>(json); }
            catch { return new GetPlayersInRoomResponse { status = 0, players = new List<string>() }; }
        }
        public struct GetQuestionResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("question")]
            public string question { get; set; }

            [JsonPropertyName("answers")]
            public Dictionary<string, string> answers { get; set; }
        }

        public struct SubmitAnswerResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("correctAnswerId")]
            public int correctAnswerId { get; set; }
        }

        public struct PlayerResult
        {
            [JsonPropertyName("username")]
            public string username { get; set; }

            [JsonPropertyName("correctAnswerCount")]
            public int correctAnswerCount { get; set; }

            [JsonPropertyName("wrongAnswerCount")]
            public int wrongAnswerCount { get; set; }

            [JsonPropertyName("averageAnswerTime")]
            public double averageAnswerTime { get; set; }
        }

        public struct GetGameResultsResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("playerResults")]
            public List<PlayerResult> results { get; set; }
        }

        public static GetQuestionResponse DeserializeGetQuestion(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<GetQuestionResponse>(json); }
            catch { return new GetQuestionResponse { status = 0 }; }
        }

        public static SubmitAnswerResponse DeserializeSubmitAnswer(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<SubmitAnswerResponse>(json); }
            catch { return new SubmitAnswerResponse { status = 0 }; }
        }

        public static GetGameResultsResponse DeserializeGetGameResults(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<GetGameResultsResponse>(json); }
            catch { return new GetGameResultsResponse { status = 0 }; }
        }
        public struct CreateRoomResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("roomId")]
            public int roomId { get; set; }
        }

        public struct GetRoomStateResponse
        {
            [JsonPropertyName("status")]
            public int status { get; set; }

            [JsonPropertyName("hasGameBegun")]
            public bool hasGameBegun { get; set; }

            [JsonPropertyName("players")]
            public List<string> players { get; set; }

            [JsonPropertyName("AnswerCount")]
            public int answerCount { get; set; }

            [JsonPropertyName("answerTimeOut")]
            public int answerTimeout { get; set; }
        }

        public static CreateRoomResponse DeserializeCreateRoom(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<CreateRoomResponse>(json); }
            catch { return new CreateRoomResponse { status = 0, roomId = -1 }; }
        }

        public static GetRoomStateResponse DeserializeGetRoomState(byte[] responseBytes)
        {
            string json = ExtractJsonString(responseBytes);
            try { return JsonSerializer.Deserialize<GetRoomStateResponse>(json); }
            catch { return new GetRoomStateResponse { status = 0 }; }
        }
    }
}