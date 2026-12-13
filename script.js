import {initializeApp} from
"https://www.gstatic.com/firebasejs/11.6.0/firebase-app.js";

import {getAuth,
    signInWithEmailAndPassword
} from
"https://www.gstatic.com/firebasejs/11.6.0/firebase-auth.js";

import {
    getDatabase,
    ref,
    onValue
  } from 
  "https://www.gstatic.com/firebasejs/11.6.0/firebase-database.js";

  const firebaseConfig = {
  apiKey: "xxxxxxxx",
  authDomain: "xxxxxxxxxxxxxx",
  databaseURL: "xxxxxxxxxxxxxx",
  projectId: "xxxxxxxxxxxxx",
  storageBucket: "xxxxxxxxxxxxx",
  messagingSenderId: "xxxxxxxx",
  appId: "xxxxxxxxxxxxxxx"
};
const app = initializeApp(firebaseConfig);

const auth = getAuth(app);

const database = getDatabase(app);

const chartCanvas = document.getElementById("water-level-chart");

const waterLevelChart = new Chart(chartCanvas, {
    type: "line",

    data: {
        labels: [],
        datasets: [
            {
                label: "Upstream Depth",
                data: [],
                borderColor: "#3b82f6",
                pointBackgroundColor: "#3b82f6",
                pointBorderColor: "#3b82f6",
                fill: false,
                tension: 0.3
            },
            {
                label: "Downstream Depth",
                data: [],
                borderColor: "#10b981",
                pointBackgroundColor: "#10b981",
                pointBorderColor: "#10b981",
                fill: false,
                tension: 0.3
            }
        ]
    },

    options: {
        responsive: true,

        scales: {
            y: {
                beginAtZero: true,
                title: {
                    display: true,
                    text: "Water Level (cm)"
                }
            },

            x: {
                title: {
                    display: true,
                    text: "Time"
                }
            }
        }
    }
});

const email = "xxxxxxxxxxxxx";

const password = "xxxxxxxx";

signInWithEmailAndPassword(auth, email, password)
   .then((userCredential) => {
    console.log("Firebase Login Successful");
    console.log(userCredential.user.uid);
   
    // Get a reference to the sensors data in the database

    const sensorsRef = ref(database, "BREACH/Device_01/Sensors");
    let previousStatus = "";
    
    // Listen for changes in the sensors data
    onValue(sensorsRef, (snapshot) => {
        const sensorData = snapshot.val();
        console.log("Sensors Data:", sensorData); 

        if(!sensorData) { 
            console.log("No sensor data available.");
            return;
        }
        //system information

        document.getElementById("connection-status").textContent = "Recieving Data";

        document.getElementById("last-updated").textContent = new Date().toLocaleString();
     
        // sensor validation
        const upstreamValid = sensorData.upstream_valid;
        const downstreamValid = sensorData.downstream_valid;


        console.log("Upstream Valid:", upstreamValid);
        console.log("Downstream Valid:", downstreamValid);

        // get actual readings from the firebase
        const upstreamDepth = Number(sensorData.Upstream_depth);
        const downstreamDepth = Number(sensorData.Downstream_depth);
         const readingsValid =
         Number.isFinite(upstreamDepth) &&
        Number.isFinite(downstreamDepth) &&
         upstreamDepth >= 0 && upstreamDepth <= 13 &&
         downstreamDepth >= 0 && downstreamDepth <= 13;

     
    
        //sensor error detection

        if(upstreamValid !== true || downstreamValid !== true || !readingsValid) {
           const statusElement = document.getElementById("blockage-status");

              statusElement.textContent = "SENSOR ERROR";   
              statusElement.style.color = "#f97316";


              if(previousStatus !== "SENSOR ERROR") {
                const alertsList = document.getElementById("alerts-list");
        
    
       if(
        alertsList.children.length === 1 &&
        alertsList.firstElementChild.textContent.includes("No alerts recorded yet.")
     ) {
        alertsList.firstElementChild.remove();
     }

     const alertMessage = document.createElement("p");

     alertMessage.className = "alert-item alert-error";

     alertMessage.textContent = "SENSOR ERROR - Check sensor connection at " +
                                 new Date().toLocaleTimeString()

     alertsList.prepend(alertMessage);
    
     while(alertsList.children.length > 10) {
        alertsList.removeChild(alertsList.lastElementChild);
     }
    
    }
    previousStatus = "SENSOR ERROR";
}   
     //calculate difference
     else {
     const waterLevelDifference = upstreamDepth - downstreamDepth;
        
        //update dashboard
        document.getElementById("upstream-level").textContent = upstreamDepth.toFixed(2);
        document.getElementById("downstream-level").textContent = downstreamDepth.toFixed(2);

        console.log("Upstream Depth:", upstreamDepth);
        console.log("Downstream Depth:", downstreamDepth);
    
        //get current time
        const currentTime = new Date().toLocaleTimeString();

        //add current time to x-axis

        waterLevelChart.data.labels.push(currentTime);
        //add upstream readings to blue line
        waterLevelChart.data.datasets[0].data.push(upstreamDepth);
        //add downstream readings to green line
        waterLevelChart.data.datasets[1].data.push(downstreamDepth);
        
        //keep only the last 30 readings on the chart
        if (waterLevelChart.data.labels.length > 30) {
            waterLevelChart.data.labels.shift();
            waterLevelChart.data.datasets[0].data.shift();
            waterLevelChart.data.datasets[1].data.shift();
        }
        //refresh the chart to show the new data
        waterLevelChart.update();

        console.log("Graph Data:", waterLevelChart.data.datasets);

        document.getElementById("level-difference").textContent = waterLevelDifference.toFixed(2);

        //determine blockage status
        let blockageStatus;
        if (waterLevelDifference >= 3) {
            blockageStatus = "CRITICAL";
        } else if (waterLevelDifference >= 1.5) {
            blockageStatus = "WARNING";
        } else if (waterLevelDifference > 0.5) {
            blockageStatus = "NEED TO MONITOR"; 
        } else {
            blockageStatus = "NORMAL";
        }
        //update blockage status
        const statusElement = document.getElementById("blockage-status");
        statusElement.textContent = blockageStatus;

        if (blockageStatus === "CRITICAL") {
            statusElement.style.color = "#ef4444";
        }
        if (blockageStatus === "WARNING") {
            statusElement.style.color = "#EAB308";
        }
        if (blockageStatus === "NEED TO MONITOR") {
            statusElement.style.color = "#60a5fa";
        }
        if (blockageStatus === "NORMAL") {
            statusElement.style.color = "#22c55e";
        }

       
        if (blockageStatus !== previousStatus) {
            if (blockageStatus !== "NORMAL") {
                const alertsList = document.getElementById("alerts-list");
                
                if (
                    alertsList.children.length === 1 &&
                    alertsList.firstElementChild.textContent.includes("No alerts recorded yet.")
                ) {
                    alertsList.firstElementChild.remove();
                }
                //create a new alert
                const alertMessage = document.createElement("p");

                //add common alert styling

                alertMessage.className = "alert-item";

                //assign the correct color class

                if (blockageStatus === "CRITICAL") {
                    alertMessage.classList.add("alert-critical");
                    alertMessage.textContent = "CRITICAL - Blockage detected";
                }

                else if (blockageStatus === "WARNING") {
                    alertMessage.classList.add("alert-warning");
                    alertMessage.textContent = "WARNING - Potential  Blockage detected";

                }

                else if (blockageStatus === "NEED TO MONITOR") {
                    alertMessage.classList.add("alert-monitor");
                    alertMessage.textContent = "NEED TO MONITOR - Water level difference detected";
                }


                alertMessage.textContent  +="at" + new Date().localeTimeString();

                while(alertsList.children.length >10) {
                    alertsList.removeChild(alertsList.lastElementChild);
                }
                
            }
  
  previousStatus = blockageStatus;
        }
    }
        
    });
})


     .catch((error) => {
        console.error("Firebase Login Failed:", error.message);
     });
    


console.log("B.R.E.A.C.H Javascript Connected!");
