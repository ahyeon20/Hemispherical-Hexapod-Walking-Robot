//==============================================================
// 3. Wi-Fi 웹 서버 핸들러
//==============================================================

void handleForward() {
  moveCommand = 1;
  walkState = 1;
  previousMillis = millis();
  server.send(200, "text/plain", "FORWARD STARTED");
}

void handleBackward() {
  moveCommand = 2;
  walkState = 1;
  previousMillis = millis();
  server.send(200, "text/plain", "BACKWARD STARTED");
}

void handleLeft() {
  moveCommand = 3;
  walkState = 1;
  previousMillis = millis();
  server.send(200, "text/plain", "LEFT TURN STARTED");
}

void handleRight() {
  moveCommand = 4;
  walkState = 1;
  previousMillis = millis();
  server.send(200, "text/plain", "RIGHT TURN STARTED");
}

void handleRollForward() {
  moveCommand = 5;
  walkState = 1;
  previousMillis = millis();
  server.send(200, "text/plain", "ROLL FORWARD STARTED");
}

void handleRollBackward() {
  moveCommand = 6;
  walkState = 1;
  previousMillis = millis();
  server.send(200, "text/plain", "ROLL BACKWARD STARTED");
}

void handleStop() {
  moveCommand = 0;
  walkState = 0;
  setAllServosAngle(90);
  server.send(200, "text/plain", "STOPPED & RESET");
}

void handleNotFound() {
  handleStop();
}

void handleRoot() {
  String html =
    "<!DOCTYPE html><html><head><title>Robot Control</title>"
    "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
    "<style>"
    "body{text-align:center;font-family:sans-serif;background:#f0f0f0;}"
    ".container{display:inline-block;padding:20px;background:white;border-radius:10px;}"
    "button{padding:15px 25px;font-size:20px;margin:5px;border:none;border-radius:8px;cursor:pointer;color:white;width:220px;}"
    ".movement{background:#4CAF50;}"
    ".turn{background:#f4a261;}"
    ".trick{background:#2a9d8f;}"
    ".stop{background:#e76f51;}"
    "</style>"
    "<script>"
    "function sendCommand(cmd){"
    "var xhttp=new XMLHttpRequest();"
    "xhttp.open('GET',cmd,true);"
    "xhttp.send();"
    "}"
    "</script>"
    "</head><body>"
    "<div class='container'>"
    "<h1>robot controller</h1>"

    "<h2>이동</h2>"
    "<button class='movement' onclick=\"sendCommand('/forward')\">⬆ forward</button>"
    "<button class='movement' onclick=\"sendCommand('/backward')\">⬇ backward</button><br>"
    "<button class='turn' onclick=\"sendCommand('/left')\">↩ ccw</button>"
    "<button class='turn' onclick=\"sendCommand('/right')\">↪ cw</button>"

    "<h2>구르기</h2>"
    "<button class='trick' onclick=\"sendCommand('/rollforward')\">➡ rollingf</button>"
    "<button class='trick' onclick=\"sendCommand('/rollbackward')\">⬅ rollingb</button>"

    "<h2>정지</h2>"
    "<button class='stop' onclick=\"sendCommand('/stop')\">STOP</button>"

    "</div></body></html>";

  server.send(200, "text/html", html);
}