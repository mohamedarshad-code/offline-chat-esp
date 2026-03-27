/* ============================================================
   FILE: /firmware/data/script.js
   ============================================================ */

const chatArea = document.getElementById('chat-area');
const msgInput = document.getElementById('message');
const sendBtn = document.getElementById('send-btn');
const connStatus = document.getElementById('conn-status');
const setupOverlay = document.getElementById('setup-overlay');
const usernameInput = document.getElementById('username-input');

let currentUser = localStorage.getItem('chat_username') || '';
let lastId = 0;
let isPolling = false;

// Initial Setup
if (currentUser) {
    setupOverlay.style.display = 'none';
    const avatar = document.getElementById('my-avatar');
    if (avatar) avatar.textContent = currentUser[0].toUpperCase();
}

function setUserName() {
    const val = usernameInput.value.trim();
    if (!val) {
        alert("Please enter a name.");
        return;
    }
    localStorage.setItem('chat_username', val);
    currentUser = val;
    setupOverlay.style.display = 'none';
    const avatar = document.getElementById('my-avatar');
    if (avatar) avatar.textContent = currentUser[0].toUpperCase();
}

async function poll() {
    if (isPolling) return;
    isPolling = true;
    try {
        const res = await fetch(`/api/msgs?since=${lastId}`);
        const data = await res.json();
        if (data.ok) {
            data.messages.forEach(msg => {
                renderMessage(msg);
                lastId = Math.max(lastId, msg.id);
            });
            updateStatus(true);
        }
    } catch (e) {
        updateStatus(false);
    } finally {
        isPolling = false;
        setTimeout(poll, 2000);
    }
}

function renderMessage(msg) {
    const isSelf = msg.user === currentUser;
    const div = document.createElement('div');
    div.className = `bubble ${isSelf ? 'self' : 'peer'}`;
    
    // In prototype, we use local time. In production, 'ts' would be mapped.
    const timestamp = new Date().toLocaleTimeString([], { hour: '2-digit', minute: '2-digit' });
    
    div.innerHTML = `
        ${!isSelf ? `<div class="bubble-user">${escapeHTML(msg.user)}</div>` : ''}
        <div class="bubble-text">${escapeHTML(msg.body)}</div>
        <div class="bubble-meta">
            <span>${timestamp}</span>
            ${isSelf ? '<span>✓✓</span>' : ''}
        </div>
    `;
    
    chatArea.appendChild(div);
    chatArea.scrollTop = chatArea.scrollHeight;
}

async function sendMessage() {
    const body = msgInput.value.trim();
    if (!body || !currentUser) return;

    msgInput.value = '';
    msgInput.style.height = 'auto'; // Reset height
    sendBtn.style.opacity = '0.5';

    try {
        const res = await fetch('/api/msg', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ username: currentUser, body: body })
        });
        const data = await res.json();
        if (!data.ok) throw new Error(data.error);
    } catch (e) {
        console.error('Failed to send:', e);
        // Optional: show local error toast
    } finally {
        sendBtn.style.opacity = '1';
    }
}

function updateStatus(online) {
    if (online) {
        connStatus.textContent = 'online';
        connStatus.style.color = '#00a884';
    } else {
        connStatus.textContent = 'reconnecting...';
        connStatus.style.color = '#8696a0';
    }
}

function escapeHTML(str) {
    const p = document.createElement('p');
    p.textContent = str;
    return p.innerHTML;
}

// Event Listeners
msgInput.addEventListener('keydown', (e) => {
    if (e.key === 'Enter' && !e.shiftKey) {
        e.preventDefault();
        sendMessage();
    }
});

msgInput.addEventListener('input', function() {
    this.style.height = 'auto';
    this.style.height = (this.scrollHeight) + 'px';
});

if (sendBtn) sendBtn.addEventListener('click', sendMessage);

// Kickstart
poll();
