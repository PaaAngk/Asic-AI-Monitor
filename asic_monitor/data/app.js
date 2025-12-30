const API_BASE = '/api';

// --- Initialization ---
document.addEventListener('DOMContentLoaded', () => {
    fetchSystem();
    fetchMiners();
    
    // Auto-refresh timers
    setInterval(fetchSystem, 5000);
    setInterval(fetchMiners, 3000); // Обновление таблицы каждые 3 сек
});

// --- Navigation ---
function showTab(tabId) {
    document.querySelectorAll('.tab-content').forEach(el => el.classList.remove('active'));
    document.querySelectorAll('.nav-btn').forEach(el => el.classList.remove('active'));
    
    document.getElementById(tabId).classList.add('active');
    // Find button that calls this function (hacky but works)
    const btns = document.querySelectorAll('.nav-btn');
    if(tabId === 'dashboard') btns[0].classList.add('active');
    if(tabId === 'settings') { btns[1].classList.add('active'); fetchConfig(); }
    if(tabId === 'logs') { btns[2].classList.add('active'); fetchLogs(); }
}

// --- Data Fetching ---

async function fetchSystem() {
    try {
        const res = await fetch(`${API_BASE}/system`);
        const data = await res.json();
        
        document.getElementById('sys-heap').innerText = (data.heap / 1024).toFixed(1) + ' KB';
        document.getElementById('sys-uptime').innerText = formatTime(data.uptime);
        document.getElementById('sys-rssi').innerText = data.wifi_rssi + ' dBm';
    } catch (e) { console.error('Sys fetch error', e); }
}

async function fetchMiners() {
    // Don't fetch if tab is not active to save bandwidth
    if (!document.getElementById('dashboard').classList.contains('active')) return;

    try {
        const res = await fetch(`${API_BASE}/miners`);
        const miners = await res.json();
        renderTable(miners);
    } catch (e) { console.error('Miner fetch error', e); }
}

async function fetchConfig() {
    try {
        const res = await fetch(`${API_BASE}/config`);
        const cfg = await res.json();
        
        document.getElementById('cfg-ssid').value = cfg.wifi.ssid || '';
        document.getElementById('cfg-pass').value = cfg.wifi.pass || '';
        document.getElementById('cfg-interval').value = cfg.system.poll_interval;
        document.getElementById('cfg-parallel').value = cfg.system.max_parallel;
        
        // Pretty print JSON for miners
        document.getElementById('cfg-miners-json').value = JSON.stringify(cfg.miners, null, 2);
    } catch (e) { alert('Failed to load config'); }
}

async function fetchLogs() {
    try {
        const res = await fetch(`${API_BASE}/logs`);
        const logs = await res.json(); // Expecting array of strings or objects
        
        // Assuming API returns array of {timestamp, msg}
        const text = logs.map(l => `[${formatTime(l.timestamp)}] ${l.msg}`).join('\n');
        document.getElementById('log-viewer').innerText = text || 'No logs yet.';
    } catch (e) { 
        document.getElementById('log-viewer').innerText = 'Error loading logs.';
    }
}

// --- Rendering ---

function renderTable(miners) {
    const tbody = document.getElementById('miner-list');
    let html = '';

    if (miners.length === 0) {
        tbody.innerHTML = '<tr><td colspan="7" style="text-align:center">No miners configured. Go to Settings.</td></tr>';
        return;
    }

    miners.forEach(m => {
        const typeStr = m.type === 1 ? 'Antminer' : (m.type === 2 ? 'IceRiver' : 'Unknown');
        const statusClass = m.online ? 'st-ok' : 'st-err';
        const statusText = m.online ? 'Online' : 'Offline';
        
        // Format Hashrate
        const hr = formatHashrate(m.hr_rt);
        
        // Format Temps (join array)
        const temps = m.temps && m.temps.length ? m.temps.join(' / ') + ' °C' : '-';
        
        // Format Fans
        const fans = m.fans && m.fans.length ? m.fans.join(' / ') : '-';

        html += `
            <tr>
                <td><span class="status-dot ${statusClass}"></span>${statusText}</td>
                <td><a href="http://${m.ip}" target="_blank" style="color:var(--accent)">${m.ip}</a></td>
                <td>${typeStr}</td>
                <td><b>${hr}</b></td>
                <td>${temps}</td>
                <td>${fans}</td>
                <td style="color: ${m.online ? '#aaa' : 'var(--danger)'}">${m.msg}</td>
            </tr>
        `;
    });

    tbody.innerHTML = html;
}

// --- Actions ---

async function saveConfig(e) {
    e.preventDefault();
    
    try {
        const minersJson = document.getElementById('cfg-miners-json').value;
        let minersArray;
        try {
            minersArray = JSON.parse(minersJson);
        } catch (err) {
            alert('Invalid JSON in Miners List!');
            return;
        }

        const payload = {
            wifi: {
                ssid: document.getElementById('cfg-ssid').value,
                pass: document.getElementById('cfg-pass').value
            },
            system: {
                poll_interval: parseInt(document.getElementById('cfg-interval').value),
                max_parallel: parseInt(document.getElementById('cfg-parallel').value)
            },
            miners: minersArray
        };

        const res = await fetch(`${API_BASE}/config`, {
            method: 'POST',
            headers: {'Content-Type': 'application/json'},
            body: JSON.stringify(payload)
        });

        if (res.ok) {
            alert('Saved! Rebooting...');
            rebootDevice();
        } else {
            alert('Error saving config');
        }
    } catch (e) { console.error(e); alert('Save failed'); }
}

async function rebootDevice() {
    await fetch(`${API_BASE}/reboot`, { method: 'POST' });
    setTimeout(() => location.reload(), 5000);
}

// --- Helpers ---

function formatHashrate(h) {
    if (!h) return '0 TH/s';
    // Input is H/s. Convert to TH/s
    const th = h / 1e12;
    return th.toFixed(2) + ' TH/s';
}

function formatTime(sec) {
    if (!sec) return '0s';
    const h = Math.floor(sec / 3600);
    const m = Math.floor((sec % 3600) / 60);
    const s = sec % 60;
    if (h > 0) return `${h}h ${m}m`;
    return `${m}m ${s}s`;
}