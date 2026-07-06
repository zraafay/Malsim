const API = {
    STATUS:  '/api/status',
    LOAD:    '/api/load',
    LAUNCH:  '/api/launch',
    REPORTS: '/api/reports',
    COMPARE: '/api/compare',
    SAMPLES: '/api/samples'
};

const LINE_DELAY = 12;

let appState = {
    loaded:   false,
    launched: false,
    samples:  [],
    busy:     false
};

function build256ColorTable() {
    const table = new Array(256);

    const std8 = [
        '#000000','#aa0000','#00aa00','#aa5500',
        '#0000aa','#aa00aa','#00aaaa','#aaaaaa'
    ];
    const hi8 = [
        '#555555','#ff5555','#55ff55','#ffff55',
        '#5555ff','#ff55ff','#55ffff','#ffffff'
    ];
    for (let i = 0; i < 8; i++)  { table[i] = std8[i]; table[i + 8] = hi8[i]; }

    for (let i = 16; i < 232; i++) {
        const idx = i - 16;
        const r = Math.floor(idx / 36);
        const g = Math.floor((idx % 36) / 6);
        const b = idx % 6;
        const rv = r ? r * 40 + 55 : 0;
        const gv = g ? g * 40 + 55 : 0;
        const bv = b ? b * 40 + 55 : 0;
        table[i] = `rgb(${rv},${gv},${bv})`;
    }

    for (let i = 232; i < 256; i++) {
        const v = (i - 232) * 10 + 8;
        table[i] = `rgb(${v},${v},${v})`;
    }
    return table;
}

const COLOR_256 = build256ColorTable();

const BASIC_FG = {
    30: '#000000', 31: '#cc0000', 32: '#00cc66', 33: '#ccaa00',
    34: '#3333cc', 35: '#cc00cc', 36: '#00cccc', 37: '#cccccc',
    90: '#666666', 91: '#ff3333', 92: '#33ff66', 93: '#ffff33',
    94: '#6666ff', 95: '#ff33ff', 96: '#33ffff', 97: '#ffffff'
};

function escapeHtml(text) {
    return text
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;');
}

function ansiToHtml(raw) {
    let html   = '';
    let i      = 0;
    let bold   = false;
    let colour = null;
    let spans  = 0;

    while (i < raw.length) {
        if (raw[i] === '\x1b' && raw[i + 1] === '[') {
            let j = i + 2;
            while (j < raw.length && raw[j] !== 'm' && j - i < 24) j++;
            if (raw[j] === 'm') {
                const seq   = raw.substring(i + 2, j);
                const codes = seq.split(';').map(Number);

                let k = 0;
                while (k < codes.length) {
                    const c = codes[k];

                    if (c === 0) {
                        while (spans > 0) { html += '</span>'; spans--; }
                        bold = false;
                        colour = null;
                    } else if (c === 1) {
                        bold = true;
                    } else if (c === 38 && codes[k + 1] === 5 && codes[k + 2] !== undefined) {
                        const idx = codes[k + 2];
                        if (idx >= 0 && idx < 256) colour = COLOR_256[idx];
                        k += 2;
                    } else if (BASIC_FG[c]) {
                        colour = BASIC_FG[c];
                    }
                    k++;
                }

                while (spans > 0) { html += '</span>'; spans--; }
                if (colour || bold) {
                    let style = '';
                    if (colour) style += `color:${colour};`;
                    if (bold)   style += 'font-weight:700;';
                    html += `<span style="${style}">`;
                    spans++;
                }

                i = j + 1;
                continue;
            }
        }

        html += escapeHtml(raw[i]);
        i++;
    }

    while (spans > 0) { html += '</span>'; spans--; }
    return html;
}

function sleep(ms) { return new Promise(r => setTimeout(r, ms)); }

function addTerminalLine(html, cssClass) {
    const terminal   = document.getElementById('terminal');
    const cursorLine = document.getElementById('cursor-line');
    const div        = document.createElement('div');
    div.className    = 'terminal-line' + (cssClass ? ' ' + cssClass : '');
    div.innerHTML    = html;
    terminal.insertBefore(div, cursorLine);
    terminal.scrollTop = terminal.scrollHeight;
}

async function streamToTerminal(rawText) {
    const lines = rawText.split('\n');
    for (const line of lines) {
        addTerminalLine(ansiToHtml(line));
        await sleep(LINE_DELAY);
    }
}

function systemMsg(text, prefix) {
    prefix = prefix || 'SYSTEM';
    addTerminalLine(
        `<span class="line-prefix">[${escapeHtml(prefix)}]</span> ${escapeHtml(text)}`,
        'system-line'
    );
}

function clearTerminal() {
    const terminal   = document.getElementById('terminal');
    const cursorLine = document.getElementById('cursor-line');
    while (terminal.firstChild && terminal.firstChild !== cursorLine) {
        terminal.removeChild(terminal.firstChild);
    }
    systemMsg('Terminal cleared.');
}

function showToast(message, type) {
    type = type || 'info';
    const container = document.getElementById('toast-container');
    const toast     = document.createElement('div');
    const icon      = type === 'success' ? '✓' : type === 'error' ? '✗' : 'ℹ';
    toast.className = `toast toast-${type}`;
    toast.innerHTML = `<span>${icon}</span><span>${escapeHtml(message)}</span>`;
    container.appendChild(toast);
    setTimeout(() => toast.remove(), 4000);
}

function showLoading(text) {
    const overlay = document.getElementById('loading-overlay');
    if (text) overlay.querySelector('.loading-text').textContent = text;
    overlay.classList.add('show');
    overlay.style.display = 'flex';
    appState.busy = true;
}

function hideLoading() {
    const overlay = document.getElementById('loading-overlay');
    overlay.classList.remove('show');
    overlay.style.display = 'none';
    appState.busy = false;
}

function updateDashboard(status) {
    if (!status) return;

    document.getElementById('stat-samples').textContent  = status.count   || 0;
    document.getElementById('stat-executed').textContent  = status.executed || 0;
    document.getElementById('stat-critical').textContent  = status.critical || 0;
    document.getElementById('stat-severity').textContent  = (status.avgSeverity || 0).toFixed(1);

    const dotLoaded   = document.getElementById('dot-loaded');
    const dotLaunched = document.getElementById('dot-launched');
    const dotServer   = document.getElementById('dot-server');
    const valLoaded   = document.getElementById('status-loaded');
    const valLaunched = document.getElementById('status-launched');

    dotServer.className = 'status-dot server-on';
    document.getElementById('status-server').className = 'status-value active';

    if (status.loaded) {
        dotLoaded.className = 'status-dot active';
        valLoaded.textContent = 'LOADED (' + status.count + ')';
        valLoaded.className = 'status-value active';
    } else {
        dotLoaded.className = 'status-dot';
        valLoaded.textContent = 'NOT LOADED';
        valLoaded.className = 'status-value';
    }

    if (status.launched) {
        dotLaunched.className = 'status-dot active';
        valLaunched.textContent = 'EXECUTED';
        valLaunched.className = 'status-value active';
    } else if (status.loaded) {
        dotLaunched.className = 'status-dot warning';
        valLaunched.textContent = 'READY';
        valLaunched.className = 'status-value warning';
    } else {
        dotLaunched.className = 'status-dot';
        valLaunched.textContent = 'STANDBY';
        valLaunched.className = 'status-value';
    }

    const avgSev     = status.avgSeverity || 0;
    const threatBar  = document.getElementById('threat-bar');
    const threatLbl  = document.getElementById('threat-label');
    threatBar.style.width = (avgSev * 10) + '%';
    if (avgSev >= 9)      { threatLbl.textContent = 'CRITICAL'; threatLbl.style.color = '#ff3366'; }
    else if (avgSev >= 7) { threatLbl.textContent = 'HIGH';     threatLbl.style.color = '#ff8800'; }
    else if (avgSev >= 5) { threatLbl.textContent = 'MEDIUM';   threatLbl.style.color = '#fbbf24'; }
    else if (avgSev > 0)  { threatLbl.textContent = 'LOW';      threatLbl.style.color = '#00ff88'; }
    else                  { threatLbl.textContent = 'N/A';      threatLbl.style.color = '#64748b'; }

    document.getElementById('sample-count-badge').textContent =
        (status.count || 0) + ' sample' + ((status.count || 0) !== 1 ? 's' : '');

    appState.loaded   = !!status.loaded;
    appState.launched = !!status.launched;
}

function renderCampaignTable(samples) {
    const tbody = document.getElementById('campaign-tbody');
    appState.samples = samples || [];

    if (!samples || samples.length === 0) {
        tbody.innerHTML = `<tr class="empty-row"><td colspan="7" class="empty-cell">
            No samples loaded. Click <strong>Load Configurations</strong> to begin.
        </td></tr>`;
        return;
    }

    let html = '';
    samples.forEach(function(s, idx) {
        const sevClass = s.severity >= 9 ? 'severity-crit'
                       : s.severity >= 7 ? 'severity-high'
                       : s.severity >= 5 ? 'severity-medium'
                       : 'severity-low';
        const sevPct   = (s.severity / 10 * 100);
        const typeClass = 'type-' + (s.type || 'unknown').toLowerCase();
        const statusBadge = s.completed
            ? '<span class="badge badge-executed">EXECUTED</span>'
            : '<span class="badge badge-pending">PENDING</span>';

        const payloadStr = s.payload
            ? escapeHtml(s.payload.name)
            : '<span style="color:#64748b">—</span>';
        const evasionStr = s.evasion
            ? escapeHtml(s.evasion.technique) + ' <span style="color:#64748b">(' + s.evasion.level + ')</span>'
            : '<span style="color:#64748b">—</span>';

        html += '<tr>';
        html += '<td style="color:#64748b;font-family:var(--font-mono);font-size:0.72rem">' + (idx + 1) + '</td>';
        html += '<td style="color:#e2e8f0;font-weight:600">' + escapeHtml(s.name) + '</td>';
        html += '<td><span class="type-badge ' + typeClass + '">' + escapeHtml(s.type) + '</span></td>';
        html += '<td>' + payloadStr + '</td>';
        html += '<td>' + evasionStr + '</td>';
        html += '<td><div class="severity-cell ' + sevClass + '">';
        html += '<div class="severity-bar-bg"><div class="severity-bar-fill" style="width:' + sevPct + '%"></div></div>';
        html += '<span class="severity-num">' + s.severity + '/10</span>';
        html += '</div></td>';
        html += '<td>' + statusBadge + '</td>';
        html += '</tr>';
    });

    tbody.innerHTML = html;
}

async function handleLoad() {
    if (appState.busy) return;
    showLoading('Loading configurations...');
    systemMsg('Loading campaign configurations from ../data/campaign_targets.csv ...');

    try {
        const res  = await fetch(API.LOAD, { method: 'POST' });
        const data = await res.json();

        if (data.success) {
            showToast('Campaign loaded: ' + data.count + ' samples', 'success');
            await streamToTerminal(data.output || '');
            renderCampaignTable(data.samples);
            updateDashboard(data.status);
        } else {
            showToast(data.error || 'Load failed', 'error');
            systemMsg(data.error || 'Load failed.', 'ERROR');
        }
    } catch (err) {
        showToast('Network error: ' + err.message, 'error');
        systemMsg('Network error: ' + err.message, 'ERROR');
    } finally {
        hideLoading();
    }
}

async function handleLaunch() {
    if (appState.busy) return;

    if (!appState.loaded) {
        showToast('Load configurations first', 'error');
        systemMsg('Cannot launch — no campaign loaded.', 'WARNING');
        return;
    }
    if (appState.launched) {
        showToast('Campaign already launched. Reload to run again.', 'info');
        systemMsg('Campaign already executed. Reload configs to re-run.', 'WARNING');
        return;
    }

    showLoading('Launching campaign...');
    systemMsg('Initiating threat campaign execution...');

    try {
        const res  = await fetch(API.LAUNCH, { method: 'POST' });
        const data = await res.json();

        if (data.success) {
            showToast('Campaign executed successfully', 'success');
            await streamToTerminal(data.output || '');
            renderCampaignTable(data.samples);
            updateDashboard(data.status);
        } else {
            showToast(data.error || 'Launch failed', 'error');
            systemMsg(data.error || 'Launch failed.', 'ERROR');
        }
    } catch (err) {
        showToast('Network error: ' + err.message, 'error');
        systemMsg('Network error: ' + err.message, 'ERROR');
    } finally {
        hideLoading();
    }
}

async function handleReports() {
    if (appState.busy) return;

    if (!appState.loaded) {
        showToast('Load configurations first', 'error');
        systemMsg('Cannot generate reports — no samples loaded.', 'WARNING');
        return;
    }

    showLoading('Generating forensic analysis...');
    systemMsg('Generating forensic reports...');

    try {
        const res  = await fetch(API.REPORTS);
        const data = await res.json();

        if (data.success) {
            showToast('Forensic reports generated', 'success');
            await streamToTerminal(data.output || '');
            updateDashboard(data.status);
        } else {
            showToast(data.error || 'Report generation failed', 'error');
            systemMsg(data.error || 'Report generation failed.', 'ERROR');
        }
    } catch (err) {
        showToast('Network error: ' + err.message, 'error');
        systemMsg('Network error: ' + err.message, 'ERROR');
    } finally {
        hideLoading();
    }
}

async function handleCompare() {
    if (appState.busy) return;

    if (!appState.launched) {
        showToast('Launch a campaign first', 'error');
        systemMsg('Cannot compare — no infection logs. Launch campaign first.', 'WARNING');
        return;
    }

    showLoading('Comparing infection logs...');
    systemMsg('Comparing infection logs...');

    try {
        const res  = await fetch(API.COMPARE);
        const data = await res.json();

        if (data.success) {
            showToast('Infection log comparison complete', 'success');
            await streamToTerminal(data.output || '');
            updateDashboard(data.status);
        } else {
            showToast(data.error || 'Comparison failed', 'error');
            systemMsg(data.error || 'Comparison failed.', 'ERROR');
        }
    } catch (err) {
        showToast('Network error: ' + err.message, 'error');
        systemMsg('Network error: ' + err.message, 'ERROR');
    } finally {
        hideLoading();
    }
}

async function fetchInitialStatus() {
    try {
        const res  = await fetch(API.STATUS);
        const data = await res.json();
        updateDashboard(data);

        if (data.loaded) {
            const sRes  = await fetch(API.SAMPLES);
            const sData = await sRes.json();
            renderCampaignTable(sData.samples);
        }
    } catch (err) {
        console.warn('Initial status fetch failed:', err);
    }
}

document.addEventListener('keydown', function(e) {
    if (e.altKey) {
        switch (e.key) {
            case '1': e.preventDefault(); handleLoad();    break;
            case '2': e.preventDefault(); handleLaunch();  break;
            case '3': e.preventDefault(); handleReports(); break;
            case '4': e.preventDefault(); handleCompare(); break;
        }
    }
    if (e.ctrlKey && e.key === 'l') {
        e.preventDefault();
        clearTerminal();
    }
});

document.addEventListener('DOMContentLoaded', function() {
    fetchInitialStatus();
    document.getElementById('dot-server').className = 'status-dot server-on';
    document.getElementById('status-server').className = 'status-value active';
});
