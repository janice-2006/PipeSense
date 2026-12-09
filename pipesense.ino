#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// =====================================================
// Wi-Fi
// =====================================================

const char* WIFI_SSID = "RRR";
const char* WIFI_PASSWORD = "12345678";

ESP8266WebServer server(80);


// =====================================================
// L298N MOTOR DRIVER PINS
// =====================================================

// LEFT MOTOR DRIVER
#define ENA D1       // GPIO5
#define IN1 D5       // GPIO14
#define IN2 D6       // GPIO12

// RIGHT MOTOR DRIVER
#define IN3 D7       // GPIO13
#define IN4 D2       // GPIO4
#define ENB D8       // GPIO15


// =====================================================
// MOTOR SPEED
// =====================================================

#define MOTOR_SPEED 800


// =====================================================
// MOVEMENT TIMES
// =====================================================

#define FORWARD_TIME 1000
#define BACKWARD_TIME 1000
#define LEFT_TIME 250
#define RIGHT_TIME 250


// =====================================================
// MOTOR STOP
// =====================================================

void stopMotors()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}


// =====================================================
// FORWARD
// IMPORTANT:
// Forward and backward were reversed on your rover,
// so these two functions are intentionally swapped.
// =====================================================

void moveForward()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  delay(FORWARD_TIME);

  stopMotors();
}


// =====================================================
// BACKWARD
// =====================================================

void moveBackward()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  delay(BACKWARD_TIME);

  stopMotors();
}


// =====================================================
// LEFT
// KEEPING YOUR ORIGINAL WORKING DIRECTION
// =====================================================

void turnLeft()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  delay(LEFT_TIME);

  stopMotors();
}


// =====================================================
// RIGHT
// KEEPING YOUR ORIGINAL WORKING DIRECTION
// =====================================================

void turnRight()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  delay(RIGHT_TIME);

  stopMotors();
}


// =====================================================
// HTML DASHBOARD
// =====================================================

const char MAIN_PAGE[] PROGMEM = R"rawliteral(

<!DOCTYPE html>

<html>

<head>

<meta charset="UTF-8">

<meta name="viewport"
      content="width=device-width,
               initial-scale=1.0,
               maximum-scale=1.0,
               user-scalable=no">

<title>FIELD ROVER</title>


<style>

/* ===================================================
   GLOBAL
   =================================================== */

* {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

body {

  background: #070b11;

  color: #ffffff;

  font-family:
    Arial,
    Helvetica,
    sans-serif;

  min-height: 100vh;

  overflow-x: hidden;
}


/* ===================================================
   HEADER
   =================================================== */

.header {

  height: 70px;

  display: flex;

  align-items: center;

  justify-content: space-between;

  padding: 0 28px;

  background: #0b1119;

  border-bottom: 1px solid #202936;
}

.logo {

  font-size: 22px;

  font-weight: 700;

  letter-spacing: 1.5px;
}

.subtitle {

  font-size: 11px;

  color: #7e8b9e;

  margin-top: 4px;

  letter-spacing: 1px;
}

.status {

  display: flex;

  align-items: center;

  gap: 9px;

  font-size: 13px;

  color: #9ba8ba;
}

.status-dot {

  width: 9px;

  height: 9px;

  border-radius: 50%;

  background: #22c55e;

  box-shadow:
    0 0 8px rgba(34,197,94,0.7);
}


/* ===================================================
   MAIN
   =================================================== */

.container {

  width: 100%;

  max-width: 1100px;

  margin: auto;

  padding: 20px;
}


/* ===================================================
   CAMERA
   =================================================== */

.camera-card {

  width: 100%;

  height: 52vh;

  min-height: 300px;

  max-height: 600px;

  background: #03070c;

  border: 1px solid #202936;

  border-radius: 20px;

  overflow: hidden;

  position: relative;

  box-shadow:
    0 15px 40px rgba(0,0,0,0.35);
}

#cameraStream {

  width: 100%;

  height: 100%;

  object-fit: contain;

  background: #03070c;

  display: none;
}


/* ===================================================
   CAMERA PLACEHOLDER
   =================================================== */

.camera-placeholder {

  position: absolute;

  inset: 0;

  display: flex;

  flex-direction: column;

  align-items: center;

  justify-content: center;

  gap: 14px;

  color: #8491a5;
}

.camera-icon {

  width: 60px;

  height: 60px;

  border: 1px solid #344052;

  border-radius: 16px;

  display: flex;

  align-items: center;

  justify-content: center;

  color: #60708a;
}

.camera-icon svg {

  width: 30px;

  height: 30px;
}

.camera-title {

  font-size: 15px;

  color: #aab5c5;
}

.camera-info {

  font-size: 12px;

  color: #66758a;
}


/* ===================================================
   CAMERA TOP BAR
   =================================================== */

.camera-topbar {

  position: absolute;

  top: 0;

  left: 0;

  right: 0;

  height: 48px;

  padding: 0 16px;

  display: flex;

  align-items: center;

  justify-content: space-between;

  background:
    linear-gradient(
      to bottom,
      rgba(0,0,0,0.65),
      transparent
    );

  z-index: 5;
}

.camera-label {

  font-size: 12px;

  letter-spacing: 1px;

  color: #d7dee9;

  font-weight: 600;
}

.camera-status {

  display: flex;

  align-items: center;

  gap: 7px;

  font-size: 11px;

  color: #8b98aa;
}

.camera-status-dot {

  width: 7px;

  height: 7px;

  border-radius: 50%;

  background: #f59e0b;
}

.camera-status-dot.connected {

  background: #22c55e;

  box-shadow:
    0 0 8px rgba(34,197,94,0.8);
}

.camera-status-dot.error {

  background: #ef4444;

  box-shadow:
    0 0 8px rgba(239,68,68,0.7);
}


/* ===================================================
   CAMERA SETTINGS
   =================================================== */

.camera-settings {

  position: absolute;

  bottom: 15px;

  right: 15px;

  z-index: 10;

  border: 1px solid #303b4d;

  background: rgba(9,14,22,0.85);

  color: #cbd5e1;

  border-radius: 10px;

  padding: 9px 13px;

  cursor: pointer;

  font-size: 12px;
}

.camera-settings:hover {

  background: #18202c;
}


/* ===================================================
   CONTROL SECTION
   =================================================== */

.control-card {

  margin-top: 22px;

  background: #0b1119;

  border: 1px solid #202936;

  border-radius: 20px;

  padding: 25px;

  display: flex;

  flex-direction: column;

  align-items: center;
}

.control-heading {

  width: 100%;

  text-align: center;

  color: #78869a;

  font-size: 11px;

  font-weight: 600;

  letter-spacing: 2px;

  margin-bottom: 22px;
}


/* ===================================================
   DIRECTION PAD
   =================================================== */

.direction-pad {

  display: grid;

  grid-template-columns:
    78px
    78px
    78px;

  grid-template-rows:
    78px
    78px
    78px;

  gap: 10px;

  justify-content: center;
}


/* ===================================================
   CONTROL BUTTON
   =================================================== */

.control-button {

  width: 78px;

  height: 78px;

  border-radius: 18px;

  border: 1px solid #293343;

  background: #141b25;

  color: #dce3ed;

  display: flex;

  align-items: center;

  justify-content: center;

  cursor: pointer;

  transition:
    transform 0.12s ease,
    background 0.12s ease,
    border 0.12s ease;

  user-select: none;

  -webkit-tap-highlight-color:
    transparent;
}

.control-button:hover {

  background: #1b2532;

  border-color: #3a475a;
}

.control-button:active {

  transform: scale(0.93);

  background: #243142;
}


/* ===================================================
   SVG ICON
   =================================================== */

.control-button svg {

  width: 30px;

  height: 30px;

  stroke: currentColor;

  fill: none;

  stroke-width: 2.3;

  stroke-linecap: round;

  stroke-linejoin: round;
}


/* ===================================================
   STOP BUTTON
   =================================================== */

.stop-button {

  background: #291219;

  border-color: #652331;

  color: #ff8b9a;
}

.stop-button:hover {

  background: #38161f;

  border-color: #853143;
}

.stop-button:active {

  background: #4a1b26;
}


/* ===================================================
   BUTTON POSITIONS
   =================================================== */

.up {

  grid-column: 2;

  grid-row: 1;
}

.left {

  grid-column: 1;

  grid-row: 2;
}

.stop {

  grid-column: 2;

  grid-row: 2;
}

.right {

  grid-column: 3;

  grid-row: 2;
}

.down {

  grid-column: 2;

  grid-row: 3;
}


/* ===================================================
   COMMAND STATUS
   =================================================== */

.command-status {

  margin-top: 22px;

  font-size: 12px;

  color: #66758a;

  height: 18px;

  text-align: center;
}

.command-status.active {

  color: #9eacbd;
}


/* ===================================================
   CAMERA MODAL
   =================================================== */

.modal {

  position: fixed;

  inset: 0;

  background: rgba(0,0,0,0.75);

  backdrop-filter: blur(7px);

  display: none;

  align-items: center;

  justify-content: center;

  z-index: 100;
}

.modal.show {

  display: flex;
}

.modal-box {

  width: min(90%, 400px);

  background: #0d141e;

  border: 1px solid #283446;

  border-radius: 18px;

  padding: 25px;

  box-shadow:
    0 25px 70px rgba(0,0,0,0.55);
}

.modal-title {

  font-size: 19px;

  font-weight: 700;

  margin-bottom: 8px;
}

.modal-text {

  font-size: 12px;

  color: #8491a5;

  line-height: 1.6;

  margin-bottom: 18px;
}

.modal-input {

  width: 100%;

  height: 45px;

  padding: 0 13px;

  border-radius: 10px;

  border: 1px solid #303c4d;

  background: #070c13;

  color: white;

  outline: none;

  font-size: 14px;
}

.modal-input:focus {

  border-color: #64748b;
}

.modal-buttons {

  display: flex;

  gap: 10px;

  margin-top: 15px;
}

.modal-button {

  flex: 1;

  height: 43px;

  border-radius: 10px;

  border: 1px solid #303c4d;

  background: #151d28;

  color: white;

  cursor: pointer;
}

.modal-button.primary {

  background: #2563eb;

  border-color: #2563eb;
}

.modal-button.primary:hover {

  background: #1d4ed8;
}


/* ===================================================
   RESPONSIVE
   =================================================== */

@media (max-width: 600px) {

  .header {

    height: 62px;

    padding: 0 17px;
  }

  .logo {

    font-size: 18px;
  }

  .container {

    padding: 12px;
  }

  .camera-card {

    height: 42vh;

    min-height: 250px;

    border-radius: 16px;
  }

  .control-card {

    margin-top: 14px;

    padding: 20px 12px;
  }

  .direction-pad {

    grid-template-columns:
      70px 70px 70px;

    grid-template-rows:
      70px 70px 70px;

    gap: 9px;
  }

  .control-button {

    width: 70px;

    height: 70px;

    border-radius: 16px;
  }
}


/* ===================================================
   LARGE SCREEN
   =================================================== */

@media (min-width: 1000px) {

  .container {

    padding-top: 25px;
  }

  .camera-card {

    height: 56vh;
  }

}

</style>

</head>


<body>


<!-- =================================================
     HEADER
     ================================================= -->

<header class="header">

  <div>

    <div class="logo">
      FIELD ROVER
    </div>

    <div class="subtitle">
      REMOTE AGRICULTURAL ROVER
    </div>

  </div>


  <div class="status">

    <span class="status-dot"></span>

    <span>ONLINE</span>

  </div>

</header>



<!-- =================================================
     MAIN
     ================================================= -->

<main class="container">


  <!-- =================================================
       CAMERA
       ================================================= -->

  <section class="camera-card">


    <div class="camera-topbar">

      <div class="camera-label">
        LIVE CAMERA
      </div>

      <div class="camera-status">

        <span
          id="cameraStatusDot"
          class="camera-status-dot">
        </span>

        <span id="cameraStatusText">
          CONNECTING
        </span>

      </div>

    </div>


    <img
      id="cameraStream"
      alt="ESP32-CAM Live Stream"
      onload="cameraConnected()"
      onerror="cameraError()"
    >


    <div
      id="cameraPlaceholder"
      class="camera-placeholder">


      <div class="camera-icon">

        <svg viewBox="0 0 24 24">

          <path
            d="M4 7h4l2-2h4l2 2h4v11H4z">
          </path>

          <circle
            cx="12"
            cy="13"
            r="3.5">
          </circle>

        </svg>

      </div>


      <div
        id="cameraTitle"
        class="camera-title">

        Connecting to camera...

      </div>


      <div
        id="cameraInfo"
        class="camera-info">

        Waiting for ESP32-CAM

      </div>

    </div>


    <button
      class="camera-settings"
      onclick="openCameraSettings()">

      Camera Settings

    </button>


  </section>



  <!-- =================================================
       ROVER CONTROLS
       ================================================= -->

  <section class="control-card">


    <div class="control-heading">
      ROVER MOVEMENT
    </div>


    <div class="direction-pad">


      <!-- FORWARD -->

      <button
        class="control-button up"
        onclick="sendCommand('forward')"
        aria-label="Forward">

        <svg viewBox="0 0 24 24">

          <path d="M12 19V5"></path>

          <path d="M6 11l6-6 6 6"></path>

        </svg>

      </button>



      <!-- LEFT -->

      <button
        class="control-button left"
        onclick="sendCommand('left')"
        aria-label="Left">

        <svg viewBox="0 0 24 24">

          <path d="M19 12H5"></path>

          <path d="M11 6l-6 6 6 6"></path>

        </svg>

      </button>



      <!-- STOP -->

      <button
        class="control-button stop stop-button"
        onclick="sendCommand('stop')"
        aria-label="Stop">

        <svg viewBox="0 0 24 24">

          <rect
            x="7"
            y="7"
            width="10"
            height="10"
            rx="1">
          </rect>

        </svg>

      </button>



      <!-- RIGHT -->

      <button
        class="control-button right"
        onclick="sendCommand('right')"
        aria-label="Right">

        <svg viewBox="0 0 24 24">

          <path d="M5 12h14"></path>

          <path d="M13 6l6 6-6 6"></path>

        </svg>

      </button>



      <!-- BACKWARD -->

      <button
        class="control-button down"
        onclick="sendCommand('backward')"
        aria-label="Backward">

        <svg viewBox="0 0 24 24">

          <path d="M12 5v14"></path>

          <path d="M18 13l-6 6-6-6"></path>

        </svg>

      </button>


    </div>


    <div
      id="commandStatus"
      class="command-status">

      Ready

    </div>


  </section>


</main>



<!-- =================================================
     CAMERA IP MODAL
     ================================================= -->

<div
  id="cameraModal"
  class="modal">

  <div class="modal-box">

    <div class="modal-title">
      Connect ESP32-CAM
    </div>

    <div class="modal-text">

      Enter the IP address shown by your
      ESP32-CAM in the Arduino Serial Monitor.

    </div>


    <input
      id="cameraIP"
      class="modal-input"
      type="text"
      placeholder="Example: 172.27.124.90"
      autocomplete="off"
    >


    <div class="modal-buttons">

      <button
        class="modal-button"
        onclick="closeCameraSettings()">

        Cancel

      </button>


      <button
        class="modal-button primary"
        onclick="connectCamera()">

        Connect

      </button>

    </div>

  </div>

</div>



<script>

/* ===================================================
   CAMERA VARIABLES
   =================================================== */

let cameraIP =
  localStorage.getItem("cameraIP");


/* ===================================================
   OPEN CAMERA SETTINGS
   =================================================== */

function openCameraSettings()
{

  document
    .getElementById("cameraModal")
    .classList.add("show");


  document
    .getElementById("cameraIP")
    .value =
    cameraIP || "";

}


/* ===================================================
   CLOSE CAMERA SETTINGS
   =================================================== */

function closeCameraSettings()
{

  document
    .getElementById("cameraModal")
    .classList.remove("show");

}


/* ===================================================
   CONNECT CAMERA
   =================================================== */

function connectCamera()
{

  let ip =
    document
      .getElementById("cameraIP")
      .value
      .trim();


  if (ip === "")
  {

    alert(
      "Please enter the ESP32-CAM IP address."
    );

    return;

  }


  ip = ip
    .replace("http://", "")
    .replace("https://", "")
    .replace("/", "");


  cameraIP = ip;


  localStorage.setItem(
    "cameraIP",
    cameraIP
  );


  closeCameraSettings();


  loadCamera();

}


/* ===================================================
   LOAD CAMERA
   =================================================== */

function loadCamera()
{

  if (!cameraIP)
  {

    document
      .getElementById("cameraModal")
      .classList.add("show");

    return;

  }


  const stream =
    document.getElementById(
      "cameraStream"
    );


  const placeholder =
    document.getElementById(
      "cameraPlaceholder"
    );


  const statusText =
    document.getElementById(
      "cameraStatusText"
    );


  const statusDot =
    document.getElementById(
      "cameraStatusDot"
    );


  statusText.innerText =
    "CONNECTING";


  statusDot.className =
    "camera-status-dot";


  placeholder.style.display =
    "flex";


  stream.style.display =
    "none";


  document
    .getElementById("cameraTitle")
    .innerText =
    "Connecting to camera...";


  document
    .getElementById("cameraInfo")
    .innerText =
    "http://" +
    cameraIP +
    ":81/stream";


  stream.src =
    "http://" +
    cameraIP +
    ":81/stream";

}


/* ===================================================
   CAMERA CONNECTED
   =================================================== */

function cameraConnected()
{

  const stream =
    document.getElementById(
      "cameraStream"
    );


  const placeholder =
    document.getElementById(
      "cameraPlaceholder"
    );


  const statusText =
    document.getElementById(
      "cameraStatusText"
    );


  const statusDot =
    document.getElementById(
      "cameraStatusDot"
    );


  stream.style.display =
    "block";


  placeholder.style.display =
    "none";


  statusText.innerText =
    "LIVE";


  statusDot.className =
    "camera-status-dot connected";

}


/* ===================================================
   CAMERA ERROR
   =================================================== */

function cameraError()
{

  const stream =
    document.getElementById(
      "cameraStream"
    );


  const placeholder =
    document.getElementById(
      "cameraPlaceholder"
    );


  const statusText =
    document.getElementById(
      "cameraStatusText"
    );


  const statusDot =
    document.getElementById(
      "cameraStatusDot"
    );


  stream.style.display =
    "none";


  placeholder.style.display =
    "flex";


  statusText.innerText =
    "OFFLINE";


  statusDot.className =
    "camera-status-dot error";


  document
    .getElementById("cameraTitle")
    .innerText =
    "Camera connection failed";


  document
    .getElementById("cameraInfo")
    .innerText =
    "Check ESP32-CAM IP and Wi-Fi connection.";

}


/* ===================================================
   MOTOR COMMAND
   =================================================== */

function sendCommand(command)
{

  const status =
    document.getElementById(
      "commandStatus"
    );


  let displayName =
    command.toUpperCase();


  if (command === "backward")
  {
    displayName = "BACKWARD";
  }


  status.innerText =
    "COMMAND: " +
    displayName;


  status.classList.add("active");


  fetch("/" + command)

    .then(response =>
    {

      if (!response.ok)
      {
        throw new Error(
          "Command failed"
        );
      }

      return response.text();

    })

    .then(data =>
    {

      status.innerText =
        "COMMAND: " +
        displayName;

    })

    .catch(error =>
    {

      status.innerText =
        "COMMAND ERROR";

    });


  setTimeout(
    function()
    {

      status.innerText =
        "Ready";

      status.classList.remove(
        "active"
      );

    },
    1200
  );

}


/* ===================================================
   KEYBOARD CONTROL
   =================================================== */

document.addEventListener(
  "keydown",
  function(event)
  {

    if (event.repeat)
      return;


    switch(event.key)
    {

      case "ArrowUp":

        sendCommand("forward");

        break;


      case "ArrowDown":

        sendCommand("backward");

        break;


      case "ArrowLeft":

        sendCommand("left");

        break;


      case "ArrowRight":

        sendCommand("right");

        break;


      case " ":

        sendCommand("stop");

        break;

    }

  }
);


/* ===================================================
   START DASHBOARD
   =================================================== */

window.onload = function()
{

  setTimeout(
    loadCamera,
    300
  );

};

</script>


</body>

</html>

)rawliteral";


// =====================================================
// WEB SERVER HANDLERS
// =====================================================

void handleRoot()
{
  server.send_P(
    200,
    "text/html",
    MAIN_PAGE
  );
}


// =====================================================
// FORWARD
// =====================================================

void handleForward()
{
  Serial.println("FORWARD");

  moveForward();

  server.send(
    200,
    "text/plain",
    "FORWARD"
  );
}


// =====================================================
// BACKWARD
// =====================================================

void handleBackward()
{
  Serial.println("BACKWARD");

  moveBackward();

  server.send(
    200,
    "text/plain",
    "BACKWARD"
  );
}


// =====================================================
// LEFT
// =====================================================

void handleLeft()
{
  Serial.println("LEFT");

  turnLeft();

  server.send(
    200,
    "text/plain",
    "LEFT"
  );
}


// =====================================================
// RIGHT
// =====================================================

void handleRight()
{
  Serial.println("RIGHT");

  turnRight();

  server.send(
    200,
    "text/plain",
    "RIGHT"
  );
}


// =====================================================
// STOP
// =====================================================

void handleStop()
{
  Serial.println("STOP");

  stopMotors();

  server.send(
    200,
    "text/plain",
    "STOP"
  );
}


// =====================================================
// SETUP
// =====================================================

void setup()
{

  Serial.begin(115200);

  delay(500);


  // ===================================================
  // MOTOR PINS
  // ===================================================

  pinMode(ENA, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENB, OUTPUT);


  // Stop rover at startup

  stopMotors();


  // ===================================================
  // WIFI
  // ===================================================

  WiFi.mode(WIFI_STA);

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );


  Serial.println();

  Serial.println(
    "Connecting to Wi-Fi..."
  );


  while (
    WiFi.status() != WL_CONNECTED
  )
  {

    delay(500);

    Serial.print(".");

  }


  Serial.println();

  Serial.println(
    "================================"
  );

  Serial.println(
    "FIELD ROVER ESP8266 DASHBOARD"
  );

  Serial.println(
    "================================"
  );


  Serial.print(
    "ESP8266 IP: "
  );

  Serial.println(
    WiFi.localIP()
  );


  Serial.println(
    "================================"
  );


  // ===================================================
  // WEB SERVER ROUTES
  // ===================================================

  server.on(
    "/",
    handleRoot
  );


  server.on(
    "/forward",
    handleForward
  );


  server.on(
    "/backward",
    handleBackward
  );


  server.on(
    "/left",
    handleLeft
  );


  server.on(
    "/right",
    handleRight
  );


  server.on(
    "/stop",
    handleStop
  );


  // ===================================================
  // START SERVER
  // ===================================================

  server.begin();


  Serial.println(
    "Web server started."
  );

}


// =====================================================
// LOOP
// =====================================================

void loop()
{

  server.handleClient();

}