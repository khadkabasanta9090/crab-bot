#ifndef IOT_HTML_H
#define IOT_HTML_H

#include <Arduino.h>

// Embedded dashboard HTML/CSS/JS served by the on-device web server.

const char INDEX_HTML[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <title>CRAB-SP Interface</title>

  <style>
    body {
      margin: 0;
      padding: 0;
      font-family: 'Segoe UI', Tahoma, sans-serif;
      background: radial-gradient(circle at top, #26264a 0, #111119 45%, #050509 100%);
      color: #ffffff;
      height: 100vh;
      overflow: hidden;
    }

    #navbar {
      width: 100%;
      height: 60px;
      background: rgba(0,0,0,0.55);
      backdrop-filter: blur(8px);
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 22px;
      box-shadow: 0 0 18px rgba(0,0,0,0.6);
    }

    .navItem {
      margin: 0 30px;
      cursor: pointer;
      opacity: 0.8;
      transition: 0.2s;
    }

    .navItem:hover {
      opacity: 1;
      transform: scale(1.08);
    }

    .page {
      display: none;
      height: calc(100vh - 60px);
      width: 100%;
      position: relative;
      padding-top: 20px;
    }

    #homePage { display: block; }

    #homeContent {
      height: 100%;
      display: flex;
      flex-direction: column;
      justify-content: center;
      align-items: center;
      text-align: center;
    }

    #homeTitle {
      font-size: 52px;
      letter-spacing: 2px;
      margin-bottom: 10px;
    }

    #homeSubtitle {
      font-size: 22px;
      opacity: 0.85;
      margin-bottom: 40px;
    }

    .orbital {
      width: 260px;
      height: 260px;
      border-radius: 50%;
      border: 2px dashed rgba(255,255,255,0.2);
      display: flex;
      justify-content: center;
      align-items: center;
      animation: spin 18s linear infinite;
    }

    .orbitalInner {
      width: 120px;
      height: 120px;
      border-radius: 50%;
      background: radial-gradient(circle, #4b7cff, #1b1b3a);
      box-shadow: 0 0 25px rgba(75,124,255,0.8);
      display: flex;
      justify-content: center;
      align-items: center;
      font-size: 20px;
    }

    @keyframes spin {
      from { transform: rotate(0deg); }
      to   { transform: rotate(360deg); }
    }

    #dateBox {
      position: absolute;
      top: 20px;
      right: 30px;
      font-size: 24px;
      text-align: right;
      opacity: 0.95;
      font-weight: 500;
    }

    #dashboardCenter {
      height: 100%;
      display: flex;
      justify-content: center;
      align-items: center;
      gap: 60px;
    }

    #statusCard {
      background: rgba(0,0,0,0.55);
      padding: 30px 40px;
      border-radius: 18px;
      box-shadow: 0 0 25px rgba(0,0,0,0.7);
      min-width: 260px;
    }

    .statusRow {
      display: flex;
      align-items: center;
      line-height: 1;
    }

    #speakerStatusText {
      margin-top: 12px;
      opacity: 0.9;
      font-size: 16px;
      display: flex;
      align-items: center;
    }

    #speakerStatusIndicator {
      width: 16px;
      height: 16px;
      border-radius: 50%;
      display: inline-block;
      margin-right: 10px;
      background: #ff4444;
      vertical-align: middle;
    }

    #statusIndicator {
      width: 16px;
      height: 16px;
      border-radius: 50%;
      display: inline-block;
      margin-right: 10px;
      background: #00ff55;
    }

    #clockCard {
      width: 260px;
      height: 260px;
      border-radius: 50%;
      border: 8px solid rgba(255,255,255,0.35);
      display: flex;
      justify-content: center;
      align-items: center;
      font-size: 46px;
      font-weight: bold;
      background: rgba(255,255,255,0.07);
    }

    /* MICROPHONE CARD - EDITED BY CLAUDE */
    #micCard {
      width: 260px;
      height: 260px;
      border-radius: 20px;
      background: rgba(0,0,0,0.55);
      box-shadow: 0 0 25px rgba(0,0,0,0.7);
      display: flex;
      flex-direction: column;
      justify-content: flex-end; /* EDITED BY CLAUDE */
      align-items: center;
      position: relative; /* EDITED BY CLAUDE */
      overflow: hidden; /* EDITED BY CLAUDE */
      padding: 16px; /* EDITED BY CLAUDE */
    }

    /* EDITED BY CLAUDE - mic label repositioned */
    #micLabel {
      font-size: 16px;
      opacity: 0.8;
      position: absolute;
      top: 12px;
      left: 16px;
      z-index: 2;
    }

    /* EDITED BY CLAUDE - mic value repositioned */
    #micValue {
      font-size: 16px;
      color: #4b7cff;
      position: absolute;
      top: 12px;
      right: 16px;
      z-index: 2;
    }

    /* EDITED BY CLAUDE - mic bar track */
    #micBarTrack {
      width: 60px;
      height: 200px;
      background: rgba(255,255,255,0.06);
      border-radius: 10px;
      position: relative;
      overflow: hidden;
    }

    /* EDITED BY CLAUDE - mic bar fill with bouncy animation */
    #micBarFill {
      width: 100%;
      height: 0%;
      position: absolute;
      bottom: 0;
      border-radius: 10px;
      background: linear-gradient(to top, #00ff55, #ffcc00, #ff4444);
      box-shadow: 0 0 16px rgba(0,255,85,0.4);
      transition: height 0.15s cubic-bezier(0.34, 1.56, 0.64, 1);
    }

    #controllerContainer {
      width: 100%;
      height: 100%;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 14px;
      padding-bottom: 16px;
    }

    #remoteTopBar {
      width: min(660px, 92vw);
      display: flex;
      justify-content: flex-start;
      align-items: center;
    }

    #connectionPill {
      background: rgba(8, 12, 34, 0.9);
      border: 1px solid rgba(120, 138, 255, 0.28);
      border-radius: 18px;
      padding: 6px 14px;
      display: flex;
      align-items: center;
      gap: 10px;
      font-size: 22px;
    }

    #connectionDot {
      width: 12px;
      height: 12px;
      border-radius: 50%;
      background: #00ff55;
      box-shadow: 0 0 12px rgba(0, 255, 85, 0.9);
    }

    #cameraFeedContainer {
      width: min(660px, 92vw);
      height: clamp(190px, 33vw, 260px);
      border-radius: 16px;
      overflow: hidden;
      border: 1px solid rgba(81, 111, 255, 0.45);
      box-shadow: inset 0 0 0 1px rgba(120, 120, 160, 0.16);
      background: #05060f;
      position: relative;
    }

    #controller {
      width: min(660px, 92vw);
      min-height: 210px;
      background: linear-gradient(180deg, rgba(38,43,84,0.88) 0%, rgba(29,31,59,0.92) 100%);
      border-radius: 44px;
      border: 1px solid rgba(155, 170, 255, 0.18);
      box-shadow: 0 12px 36px rgba(0,0,0,0.5), inset 0 1px 0 rgba(255,255,255,0.08);
      padding: 18px 22px;
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 16px;
    }

    .remoteCol {
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 10px;
    }

    .dpad {
      display: grid;
      grid-template-columns: repeat(3, 44px);
      grid-template-rows: repeat(3, 44px);
      gap: 6px;
    }

    .ctrlBtn {
      width: 44px;
      height: 44px;
      background: rgba(255,255,255,0.1);
      border: 2px solid rgba(255,255,255,0.12);
      border-radius: 12px;
      display: flex;
      justify-content: center;
      align-items: center;
      font-size: 22px;
      cursor: pointer;
      transition: 0.15s;
      user-select: none;
    }

    .ctrlBtn:hover {
      background: rgba(255,255,255,0.2);
      transform: translateY(-1px);
    }

    .ctrlBtn.empty {
      background: transparent;
      border-color: transparent;
      cursor: default;
    }

    .modeWrap {
      background: rgba(6,8,22,0.7);
      border: 1px solid rgba(169, 177, 255, 0.28);
      border-radius: 20px;
      padding: 3px;
      display: flex;
      gap: 3px;
    }

    .modeBtn {
      min-width: 70px;
      height: 34px;
      border-radius: 17px;
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 20px;
      color: rgba(255,255,255,0.65);
      cursor: pointer;
    }

    .modeBtn.active {
      background: #4a78ff;
      color: #fff;
      box-shadow: 0 8px 18px rgba(74, 120, 255, 0.35);
    }

    #muteBtn {
      width: 50px;
      height: 50px;
      border-radius: 50%;
      font-size: 24px;
      background: rgba(255,255,255,0.14);
      border: 2px solid rgba(255,255,255,0.2);
      display: flex;
      justify-content: center;
      align-items: center;
      cursor: pointer;
      transition: 0.15s;
    }

    #muteBtn.active {
      background: #ff4d4d;
      box-shadow: 0 0 16px rgba(255, 77, 77, 0.75);
    }

    #volumeWrap {
      width: 170px;
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 6px;
      margin-top: 2px;
    }

    #volumeLabel {
      font-size: 14px;
      opacity: 0.82;
    }

    #volumeSlider {
      width: 100%;
      accent-color: #4a78ff;
      cursor: pointer;
    }

    .clawTitle {
      font-size: 21px;
      opacity: 0.85;
      margin-bottom: 2px;
    }

    .clawTop {
      display: flex;
      align-items: center;
      gap: 12px;
    }

    .clawIcon {
      font-size: 26px;
      color: #6ea2ff;
    }

    .actionBtn {
      min-width: 70px;
      height: 48px;
      padding: 0 8px;
      border-radius: 12px;
      background: rgba(255,255,255,0.1);
      border: 2px solid rgba(255,255,255,0.12);
      display: flex;
      flex-direction: column;
      justify-content: center;
      align-items: center;
      gap: 2px;
      cursor: pointer;
      transition: 0.15s;
      font-size: 14px;
    }

    .actionBtn:hover {
      background: rgba(255,255,255,0.2);
    }

    .actionBtnsBottom {
      display: flex;
      gap: 10px;
    }

    .clawLiftSection {
      display: flex;
      flex-direction: column;
      gap: 4px;
      width: 100%;
      margin-top: 6px;
    }

    .clawLiftBtns {
      display: flex;
      gap: 10px;
    }

    .clawLiftBtn {
      flex: 1;
      height: 44px;
      border-radius: 12px;
      background: rgba(255,255,255,0.1);
      border: 2px solid rgba(255,255,255,0.12);
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 14px;
      cursor: pointer;
      transition: 0.15s;
      user-select: none;
    }

    .clawLiftBtn:hover {
      background: rgba(255,255,255,0.2);
      transform: translateY(-1px);
    }

    .clawControls {
      display: flex;
      flex-direction: column;
      gap: 10px;
      width: 210px;
      align-items: stretch;
    }

    .clawControlRow {
      display: flex;
      flex-direction: column;
      gap: 4px;
    }

    .clawControlLabel {
      font-size: 13px;
      opacity: 0.82;
      text-align: left;
      letter-spacing: 0.04em;
      text-transform: uppercase;
    }

    .clawControlBtns {
      display: flex;
      gap: 8px;
    }

    .clawControlBtn {
      flex: 1;
      height: 42px;
      border-radius: 12px;
      background: rgba(255,255,255,0.1);
      border: 2px solid rgba(255,255,255,0.12);
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 14px;
      cursor: pointer;
      transition: 0.15s;
      user-select: none;
    }

    .clawControlBtn:hover {
      background: rgba(255,255,255,0.2);
      transform: translateY(-1px);
    }

    #remoteStatusLine {
      width: min(660px, 92vw);
      height: 38px;
      border-radius: 12px;
      border: 1px solid rgba(255,255,255,0.12);
      background: rgba(2,4,12,0.75);
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 18px;
      opacity: 0.8;
    }

    @media (max-width: 880px) {
      #controller {
        flex-direction: column;
        border-radius: 28px;
        padding: 18px;
      }
      .remoteCol {
        width: 100%;
      }
    }

  </style>
</head>

<body>

  <div id="navbar">
    <span class="navItem" onclick="showPage('homePage')">Home</span>
    <span class="navItem" onclick="showPage('dashboardPage')">Dashboard</span>
    <span class="navItem" onclick="showPage('remotePage')">Remote Control</span>
  </div>

  <!-- HOME PAGE -->
  <div id="homePage" class="page">
    <div id="homeContent">
      <div id="homeTitle">CRAB-SP Control Hub</div>
      <div id="homeSubtitle">Real-time Control</div>
      <div class="orbital">
        <div class="orbitalInner">ONLINE</div>
      </div>
    </div>
  </div>

  <!-- DASHBOARD PAGE -->
  <div id="dashboardPage" class="page">
    <div id="dateBox">
      <div id="dayName">---</div>
      <div id="dateText">--/--/----</div>
    </div>

    <div id="dashboardCenter">
      <div id="statusCard">
        <div class="statusRow">
          <span id="statusIndicator"></span>
          <span id="statusText">Status: ...</span>
        </div>
        <div id="speakerStatusText"><span id="speakerStatusIndicator"></span><span id="speakerStatusLabel">Speaker: ...</span></div>
      </div>

      <div id="clockCard">
        <span id="clockText">--:--:--</span>
      </div>

      <!-- EDITED BY CLAUDE - mic bar visualization -->
      <div id="micCard">
        <div id="micLabel">Mic Level</div>
        <div id="micValue">---</div>
        <div id="micBarTrack">
          <div id="micBarFill"></div>
        </div>
      </div>
    </div>
  </div>

<!-- REMOTE CONTROL PAGE -->
<div id="remotePage" class="page">
  <div id="controllerContainer">

    <div id="remoteTopBar">
      <div id="connectionPill">
        <span id="connectionDot"></span>
        <span>Connected</span>
      </div>
    </div>

    <!-- CAMERA FEED -->
    <div id="cameraFeedContainer">
      <img id="cameraFeed" src="" style="width: 100%; height: 150%; object-fit: cover;" /> <!-- EDITED BY CLAUDE - lazy load camera -->
    </div>

    <!-- CONTROLLER -->
    <div id="controller">
      <div class="remoteCol">
        <div class="dpad">
          <div class="ctrlBtn empty"></div>
          <div class="ctrlBtn" onclick="sendCmd('walk_forward'); setRemoteStatus('Pod Forward');">▲</div>
          <div class="ctrlBtn empty"></div>

          <div class="ctrlBtn" onclick="sendCmd('walk_left'); setRemoteStatus('Pod Left');">◀</div>
          <div class="ctrlBtn" onclick="sendCmd('walk_stop'); setRemoteStatus('Stop');">■</div>
          <div class="ctrlBtn" onclick="sendCmd('walk_right'); setRemoteStatus('Pod Right');">▶</div>

          <div class="ctrlBtn empty"></div>
          <div class="ctrlBtn" onclick="sendCmd('walk_backward'); setRemoteStatus('Pod Backward');">▼</div>
          <div class="ctrlBtn empty"></div>
        </div>
      </div>

      <div class="remoteCol">
        <div class="modeWrap">
          <div id="manualModeBtn" class="modeBtn" onclick="setControlMode('manual')">Manual</div>
          <div id="autoModeBtn" class="modeBtn active" onclick="setControlMode('auto')">Auto</div>
        </div>
        <div id="muteBtn" onclick="toggleMute(); setRemoteStatus('Speaker toggled');">🔊</div>
        <div id="volumeWrap">
          <div id="volumeLabel">Volume: <span id="volumeValue">80%</span></div>
          <input
            id="volumeSlider"
            type="range"
            min="0"
            max="100"
            value="80"
            oninput="setSpeakerVolume(this.value); setRemoteStatus('Volume: ' + this.value + '%');"
          />
        </div>
      </div>

      <div class="remoteCol">
        <div class="clawTitle">CLAW</div>
        <div class="clawTop">
          <div class="ctrlBtn" onclick="sendCmd('triangle'); setRemoteStatus('Claw Rotate Left');">↻</div>
          <div class="clawIcon">🦀</div>
          <div class="ctrlBtn" onclick="sendCmd('circle'); setRemoteStatus('Claw Rotate Right');">↺</div>
        </div>
        <div class="actionBtnsBottom">
          <div class="actionBtn" onclick="sendCmd('square'); setRemoteStatus('Claw Open');"><span>〉- -〈</span><span>Open</span></div>
          <div class="actionBtn" onclick="sendCmd('cross'); setRemoteStatus('Claw Close');"><span>〉- -〈</span><span>Close</span></div>
        </div>
        <div class="clawLiftSection">
          <div class="clawControlLabel">Lift</div>
          <div class="clawLiftBtns">
            <div class="clawLiftBtn" onclick="sendCmd('claw_lift_up'); setRemoteStatus('Claw Lift Up');">▲ Up</div>
            <div class="clawLiftBtn" onclick="sendCmd('claw_lift_down'); setRemoteStatus('Claw Lift Down');">▼ Down</div>
          </div>
        </div>
      </div>
    </div>

    <div id="remoteStatusLine">Ready - press any control</div>
  </div>
</div>

  <script>
    // EDITED BY CLAUDE - simple page switching, camera on port 81 works independently
    let muteEnabled = false;
    let controlMode = 'auto';
    let speakerVolume = 80;

    function setControlMode(mode) {
      controlMode = (mode === 'manual') ? 'manual' : 'auto';
      const manualBtn = document.getElementById('manualModeBtn');
      const autoBtn = document.getElementById('autoModeBtn');
      if (!manualBtn || !autoBtn) return;

      if (controlMode === 'manual') {
        manualBtn.classList.add('active');
        autoBtn.classList.remove('active');
      } else {
        autoBtn.classList.add('active');
        manualBtn.classList.remove('active');
      }

      setRemoteStatus('Mode: ' + (controlMode === 'manual' ? 'Manual' : 'Auto'));
    }

    function setMuteButtonState(isMuted) {
      muteEnabled = !!isMuted;
      const btn = document.getElementById('muteBtn');
      if (!btn) return;
      if (muteEnabled) {
        btn.classList.add('active');
      } else {
        btn.classList.remove('active');
      }
    }
    
    function showPage(page) {
      document.querySelectorAll('.page').forEach(p => p.style.display = 'none');
      document.getElementById(page).style.display = 'block';

      var cam = document.getElementById('cameraFeed');
      if (page === 'remotePage') {
        cam.src = 'http://' + location.hostname + ':81/stream';                           // EDITED BY CLAUDE - port 81
      } else {
        var container = document.getElementById('cameraFeedContainer');                    // EDITED BY CLAUDE
        cam.removeAttribute('src');                                                       // EDITED BY CLAUDE
        var newImg = document.createElement('img');                                        // EDITED BY CLAUDE
        newImg.id = 'cameraFeed';                                                         // EDITED BY CLAUDE
        newImg.style = 'width:100%;height:100%;object-fit:cover;';                        // EDITED BY CLAUDE
        container.replaceChild(newImg, cam);                                              // EDITED BY CLAUDE
      }
    }

    async function refreshStatus() {
      const res = await fetch('/api/status');
      const data = await res.json();
      document.getElementById('statusText').innerText = 'Status: ' + data.device_status;
      document.getElementById('statusIndicator').style.background =
        data.device_status.toLowerCase() === 'online' ? '#00ff55' : '#ff4444';

      const speakerState = data.speaker_status || (data.muted ? 'Muted' : 'Playing');
      const speakerMuted = (speakerState.toLowerCase() === 'muted') || (data.muted === true);
      document.getElementById('speakerStatusLabel').innerText = 'Speaker: ' + speakerState;
      document.getElementById('speakerStatusIndicator').style.background =
        speakerMuted ? '#ff4444' : '#00ff55';
    }

    async function refreshMic() {
      const res = await fetch('/api/mic');
      const data = await res.json();
      var level = data.mic;
      document.getElementById('micValue').innerText = level;
      var pct = Math.min((level / 8000) * 100, 100);                                   // EDITED BY CLAUDE
      document.getElementById('micBarFill').style.height = pct + '%';                   // EDITED BY CLAUDE
    }

    function updateClock() {
      const now = new Date();
      const hh = String(now.getHours()).padStart(2, '0');
      const mm = String(now.getMinutes()).padStart(2, '0');
      const ss = String(now.getSeconds()).padStart(2, '0');
      document.getElementById('clockText').innerText = `${hh}:${mm}:${ss}`;

      const days = ["Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"];
      document.getElementById('dayName').innerText = days[now.getDay()];
      document.getElementById('dateText').innerText = now.toLocaleDateString();
    }

    function sendCmd(cmd) {
      fetch(`/api/remote?cmd=${cmd}`);
    }

    async function refreshVolumeState() {
      const res = await fetch('/api/volume');
      const data = await res.json();
      if (typeof data.volume === 'number') {
        speakerVolume = Math.max(0, Math.min(100, data.volume));
        const slider = document.getElementById('volumeSlider');
        const valueLabel = document.getElementById('volumeValue');
        if (slider) slider.value = speakerVolume;
        if (valueLabel) valueLabel.innerText = speakerVolume + '%';
      }
    }

    async function setSpeakerVolume(value) {
      speakerVolume = Math.max(0, Math.min(100, Number(value)));
      const valueLabel = document.getElementById('volumeValue');
      if (valueLabel) valueLabel.innerText = speakerVolume + '%';
      await fetch(`/api/volume?value=${speakerVolume}`);
    }

    async function refreshMuteState() {
      const res = await fetch('/api/mute/state');
      const data = await res.json();
      setMuteButtonState(data.muted === true);
    }

    async function toggleMute() {
      const res = await fetch('/api/remote?cmd=left');
      const data = await res.json();
      if (typeof data.muted !== 'undefined') {
        setMuteButtonState(data.muted === true);
      }
    }

    function setRemoteStatus(text) {
      const el = document.getElementById('remoteStatusLine');
      if (!el) return;
      el.innerText = text;
    }

    setInterval(refreshStatus, 1000);
    setInterval(updateClock, 1000);
    setInterval(refreshMic, 200);
    setInterval(refreshMuteState, 1000);
    setInterval(refreshVolumeState, 2000);

    refreshStatus();
    updateClock();
    refreshMic();
    refreshMuteState();
    refreshVolumeState();
    setControlMode('auto');
  </script>

</body>
</html>
)HTML";

#endif // IOT_HTML_H
