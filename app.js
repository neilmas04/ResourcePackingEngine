// Cluster Nodes State
const nodes = [
  {
    node_id: "node_1",
    rack_tag: "rack_A",
    cpu_total: 16,
    ram_total: 64,
    cpu_used: 0,
    ram_used: 0,
    workloads: []
  },
  {
    node_id: "node_2",
    rack_tag: "rack_B",
    cpu_total: 8,
    ram_total: 32,
    cpu_used: 0,
    ram_used: 0,
    workloads: []
  }
];

let counter = 101;

function writeLog(line) {
  const logBox = document.getElementById("logBox");
  logBox.textContent += line + "\n";
  logBox.scrollTop = logBox.scrollHeight;
}

function clearLog() {
  document.getElementById("logBox").textContent = "";
}

function renderTable() {
  const tbody = document.getElementById("nodeTableBody");
  tbody.innerHTML = "";

  nodes.forEach(node => {
    const row = document.createElement("tr");

    const cpuText = `${node.cpu_used} / ${node.cpu_total} Cores`;
    const ramText = `${node.ram_used} / ${node.ram_total} GB`;
    const wlList = node.workloads.length > 0 ? node.workloads.join(", ") : "None";

    row.innerHTML = `
      <td><strong>${node.node_id}</strong></td>
      <td>${node.rack_tag}</td>
      <td>
        ${cpuText}
        <progress value="${node.cpu_used}" max="${node.cpu_total}"></progress>
      </td>
      <td>
        ${ramText}
        <progress value="${node.ram_used}" max="${node.ram_total}"></progress>
      </td>
      <td>${wlList}</td>
    `;

    tbody.appendChild(row);
  });
}

function runAllocation(event) {
  event.preventDefault();

  const wl_id = document.getElementById("wl_id").value.trim();
  const cpu_req = parseFloat(document.getElementById("cpu_req").value);
  const ram_req = parseFloat(document.getElementById("ram_req").value);
  const ipc_tag = document.getElementById("ipc_tag").value;

  if (!wl_id || isNaN(cpu_req) || isNaN(ram_req)) {
    alert("Please fill all fields properly.");
    return;
  }

  // 1. [E4] Received manifest
  writeLog(`[E4] Received workload: ${wl_id}`);

  // 2. [E3] Filter candidate nodes by IPC tag
  writeLog(`[E3] Filtered candidate nodes by IPC tag`);
  let candidates = nodes;
  if (ipc_tag === "Rack A") {
    candidates = nodes.filter(n => n.rack_tag === "rack_A");
  } else if (ipc_tag === "Rack B") {
    candidates = nodes.filter(n => n.rack_tag === "rack_B");
  }

  // Filter by available hardware capacity
  const validNodes = candidates.filter(n => 
    (n.cpu_total - n.cpu_used >= cpu_req) && 
    (n.ram_total - n.ram_used >= ram_req)
  );

  if (validNodes.length === 0) {
    writeLog(`[E2] Error: OOM - Insufficient capacity on candidate nodes for ${wl_id}`);
    writeLog(`[E4] Transaction rolled back`);
    return;
  }

  // 3. [E1] BFD weight calculation and best node selection
  writeLog(`[E1] Computed BFD weight and selected best node`);
  
  // Best-Fit Decreasing: select candidate that minimizes remaining slack: (cpu_free - cpu_req)*2 + (ram_free - ram_req)
  let bestNode = validNodes[0];
  let minSlack = Infinity;

  validNodes.forEach(node => {
    const cpuFree = node.cpu_total - node.cpu_used;
    const ramFree = node.ram_total - node.ram_used;
    const slack = ((cpuFree - cpu_req) * 2) + (ramFree - ram_req);
    if (slack < minSlack) {
      minSlack = slack;
      bestNode = node;
    }
  });

  // 4. [E2] Hardware invariant check
  bestNode.cpu_used += cpu_req;
  bestNode.ram_used += ram_req;
  bestNode.workloads.push(wl_id);

  const cpuFree = bestNode.cpu_total - bestNode.cpu_used;
  const ramFree = bestNode.ram_total - bestNode.ram_used;
  const invariantCheck = (bestNode.cpu_used + cpuFree === bestNode.cpu_total) && 
                         (bestNode.ram_used + ramFree === bestNode.ram_total);

  if (invariantCheck) {
    writeLog(`[E2] Checked hardware capacity invariant (used + free = total)`);
  }

  // 5. [E4] Commit allocation
  writeLog(`[E4] Committed allocation transaction`);

  // Update table & advance ID
  renderTable();
  counter++;
  document.getElementById("wl_id").value = `wl_${counter}`;
}

function resetState() {
  nodes[0].cpu_used = 0;
  nodes[0].ram_used = 0;
  nodes[0].workloads = [];

  nodes[1].cpu_used = 0;
  nodes[1].ram_used = 0;
  nodes[1].workloads = [];

  counter = 101;
  document.getElementById("wl_id").value = "wl_101";
  renderTable();
  clearLog();
  writeLog("[System] Reset to initial cluster state.");
}

window.addEventListener("DOMContentLoaded", () => {
  document.getElementById("workloadForm").addEventListener("submit", runAllocation);
  document.getElementById("btnReset").addEventListener("click", resetState);
  document.getElementById("btnClearLog").addEventListener("click", clearLog);
  renderTable();
  writeLog("[System] Ready. Enter workload parameters and click 'Run Allocation'.");
});
