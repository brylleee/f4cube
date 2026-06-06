import { TNSRecorder } from '@nativescript-community/audio';
import { knownFolders, path } from '@nativescript/core';
import { createViewModel } from './main-view-model';

const espIp = "192.168.4.1";
const espUdpPort = 41151;

const delay = ms => new Promise(r => setTimeout(r, ms));

let executor = java.util.concurrent.Executors.newSingleThreadExecutor();
let recorder = new TNSRecorder;

let socket;
let address;

let movementAnimationRunning = false;
let volumeAnimationRunning = false;

export function onNavigatingTo(args) {
  const page = args.object
  page.bindingContext = createViewModel()

  initUdp();
}

function initUdp() {
  if (android.os.Build.VERSION.SDK_INT > 9) {
    const policy = new android.os.StrictMode.ThreadPolicy.Builder().permitAll().build();
    android.os.StrictMode.setThreadPolicy(policy);
    console.log("[UDP] StrictMode bypass applied successfully.");
  }

  executor.submit(new java.lang.Runnable({
    run: () => {
      const InetAddress = java.net.InetAddress;
      const DatagramSocket = java.net.DatagramSocket;

      address = InetAddress.getByName(espIp);
      socket = new DatagramSocket();
    }
  }))
}

function sendPayloadUdp(payload) {
  executor.submit(new java.lang.Runnable({
    run: () => {
      const DatagramPacket = java.net.DatagramPacket;
      const packet = new DatagramPacket(payload, payload.length, address, espUdpPort);
    
      socket.send(packet);
    }
  }));
}

async function volumeAnimation() {
  console.log("Volume Animation running.....");
  if(volumeAnimationRunning) {
    volumeAnimationRunning = false;
    return;
  }

  volumeAnimationRunning = true;

  try {
    if (!recorder.hasRecordPermission()) { 
      console.log("Requesting missing mic permission...");
      const recordPermission = await recorder.requestRecordPermission();
      
      if (!recordPermission) {
        android.widget.Toast.makeText(
          com.tns.NativeScriptApplication.getInstance(),
          'No mic permission',
          android.widget.Toast.LENGTH_SHORT
        ).show();
        return;
      }
    }

    console.log("Temp path setup...");
    const tempPath = path.join(knownFolders.temp().path, 'rec.mp4');

    console.log("Record starting...");
    await recorder.start({
      filename: tempPath,
      metering: true,
      errorCallback: (err) => {
        console.error("Mic callback error:", err);
        android.widget.Toast.makeText(
          com.tns.NativeScriptApplication.getInstance(),
          'Mic fail',
          android.widget.Toast.LENGTH_SHORT
        ).show();
      }
    });

    console.log("Starting UDP blaster...");

    while (volumeAnimationRunning) {
      const rawMeter = recorder.getMeters(); 
      
      const noiseFloor = 300; 
      
      const maxExpectedAmplitude = 4000; 
      
      let adjustedMeter = rawMeter;
      if (adjustedMeter < noiseFloor) adjustedMeter = noiseFloor;
      if (adjustedMeter > maxExpectedAmplitude) adjustedMeter = maxExpectedAmplitude;

      const dynamicRange = maxExpectedAmplitude - noiseFloor;
      const currentLevel = adjustedMeter - noiseFloor;

      const loudness = (currentLevel / dynamicRange) * 255;
      
      console.log(`Raw: ${rawMeter} -> Loudness sent: ${Math.round(loudness)}`);
      
      const buffer = Array.create('byte', 1);
      buffer[0] = Math.round(loudness);
      sendPayloadUdp(buffer);
      
      await delay(100);
    }

    console.log("Exiting volume animation...");

  } catch (error) {
    console.error("CRITICAL ERROR IN volumeAnimation:", error);
  }
}

function movementAnimation() {
  console.log("Starting movement animation...");

  if(movementAnimationRunning) { 
    return;
  }

  try {
    const context = com.tns.NativeScriptApplication.getInstance();
    const sensorManager = context.getSystemService(android.content.Context.SENSOR_SERVICE);
    const motionSensor = sensorManager.getDefaultSensor(android.hardware.Sensor.TYPE_ACCELEROMETER);

    if(!motionSensor) {
      android.widget.Toast.makeText(
          com.tns.NativeScriptApplication.getInstance(),
          'No motion sensor',
          android.widget.Toast.LENGTH_SHORT
        ).show();
      return;
    }

    console.log("Setting up motion listener...");

    const motionListener = new android.hardware.SensorEventListener({
      onSensorChanged: (event) => {
        const rawX = event.values[0];
        const rawY = event.values[1];

        const buffer = Array.create('byte', 2);

        buffer[1] = 255 - (((rawX + 9.81) / 19.62) * 255.0);
        buffer[0] = ((rawY + 9.81) / 19.62) * 255.0;

        sendPayloadUdp(buffer);
      },
      onAccuracyChanged: (p0, p1) => {}
    });

    console.log("Registering...");

    sensorManager.registerListener(
      motionListener,
      motionSensor,
      android.hardware.SensorManager.SENSOR_DELAY_GAME
    );

    movementAnimationRunning  = true;
  } catch(e) {
    console.error(e);
  }
}

export function onButtonTap(args) {
  const buttonId = args.object.id;
  console.log("Button tapped: " + buttonId);

  if(buttonId == "volume") {
    volumeAnimation();
  } else {
    volumeAnimationRunning = false;
  }

  if(buttonId == "movement") {
    movementAnimation();
  } else {
    movementAnimationRunning = false;
  }

  const url = `http://${espIp}/${buttonId}`;
  
  fetch(url)
    .then(response => {
      if (response.ok) {
        console.log(`Command sent successfully to ${url}`);
      } else {
        console.warn(`Command failed: ${buttonId}, Status: ${response.status}`);
      }
    })
    .catch(error => {
      console.error(`Error sending command to ${url}:`, error);
    });
}

export function onButtonTouch(args) {
  const view = args.object;
  if (args.action === "down") {
    view.opacity = 0.6;
  } else if (args.action === "up" || args.action === "cancel") {
    view.opacity = 1.0;
  }
}
