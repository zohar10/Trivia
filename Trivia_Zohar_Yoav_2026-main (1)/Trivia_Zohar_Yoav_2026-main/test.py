import socket
import json
import struct
import time

def interact(sock, code, data):
    json_bytes = json.dumps(data).encode('utf-8')
    header = struct.pack('!BI', code, len(json_bytes))
    sock.sendall(header + json_bytes)
    res_code = struct.unpack('!B', sock.recv(1))[0]
    res_len = struct.unpack('!I', sock.recv(4))[0]
    res_json = sock.recv(res_len).decode()
    
    print(f"[{sock.getsockname()[1]}] Sent Code {code} -> Server Response [{res_code}]: {res_json}")
    return json.loads(res_json)

def run_client_scenario():
    print("=== איתחול סימולציית חדרים ===")
    print("\n--- משתמש 1 מתחבר ומבצע Login ---")
    client1 = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client1.connect(('127.0.0.1', 8200))
    
    login_user1 = {"username": "something1", "password": "123456"}
    interact(client1, 1, login_user1)  
    
    print("\n--- משתמש 1 מייצר חדר ---")
    create_room_data = {
        "roomName": "Yoav & Zohar's Room",
        "maxUsers": 4,
        "questionCount": 5,
        "answerTimeout": 10
    }
    interact(client1, 105, create_room_data) 
    print("\n--- משתמש 2 מתחבר, מבצע Signup ואז Login ---")
    client2 = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client2.connect(('127.0.0.1', 8200))
    signup_user2 = {
        "username": "zohar123", 
        "password": "password123", 
        "email": "zohar@magshimim.com"
    }
    interact(client2, 2, signup_user2)
    login_user2 = {"username": "zohar123", "password": "password123"}
    interact(client2, 1, login_user2)
    print("\n--- משתמש 2 מצטרף לחדר מספר 1 ---")
    join_room_data = {
        "roomId": 1  
    }
    interact(client2, 107, join_room_data)
    
    time.sleep(2)
    
    print("\n--- סגירת חיבורים ---")
    client1.close()
    client2.close()

if __name__ == "__main__":
    run_client_scenario()