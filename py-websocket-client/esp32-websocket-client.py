import websocket
import json
import threading
import time
from typing import Callable, Dict

class ESP32WebSocketClient:
    def __init__(self, ip_address="192.168.1.100", port=81):
        self.ws_url = f"ws://{ip_address}:{port}/"
        self.ws = websocket.WebSocketApp(
            self.ws_url,
            on_open=self.on_open,
            on_message=self.on_receive_msg,
            on_error=self.on_error,
            on_close=self.on_close
        )
        self.connected = False
        self.msg_received = ""

    def on_error(self, ws, error):
        print("[WebSocket Error]:", error)

    def on_close(self, ws, close_status_code, close_msg):
        self.connected = False
        print("[WebSocket Closed]")

    def on_open(self, ws):
        self.connected = True
        print("[WebSocket Connected]")

    def on_receive_msg(self, ws, message):
        self.msg_received = message

    def start(self):
        websocket.enableTrace(False)
        print(f"[Connecting to] {self.ws_url}")
        self.thread = threading.Thread(target=self.ws.run_forever)
        self.thread.daemon = True
        self.thread.start()

        # Wait until connected or timeout
        for _ in range(50):
            if self.connected:
                break
            time.sleep(0.1)

        if not self.connected:
            print("[Error] Connection to ESP32 WebSocket failed.")

    def send_and_receive(self, cmd_route, val1=0, val2=0, val3=0, timeout=0.5):
        try:
          self.msg_received = ""
          cmd_str = cmd_route+","+str(val1)+","+str(val2)+","+str(val3)
          self.ws.send(cmd_str)
          prev_time = time.time()
          while self.msg_received == "":
              if time.time()-prev_time > timeout:
                self.msg_received = "0"
          return self.msg_received
        except:
          raise Exception("[Error] Getting response from controller")
        



# -------- User Interaction (outside class) -------- #

def run_user_interface(client: ESP32WebSocketClient):
    comm_frequency = 20 #Hz
    while True:
        msg = client.send_and_receive("/sensor")
        print ("message_received: ", msg)
        time.sleep(1.0/comm_frequency)

if __name__ == "__main__":
    client = ESP32WebSocketClient(ip_address="10.83.168.199", port=81)
    client.start()
    
    # Manual CLI interaction
    run_user_interface(client)