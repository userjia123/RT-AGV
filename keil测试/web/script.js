


const processingInfo = document.getElementById('processing-info');
const transportInfo = document.getElementById('transport-info');
const materialInfo = document.getElementById('material-info');
const inventoryInfo = document.getElementById('inventory-info');

const socket = new WebSocket('ws://localhost:8081');

socket.onmessage = function(event) {
    const data = JSON.parse(event.data);

    if (data.type === 'processing') {
        processingInfo.innerHTML = `
            <p>加工进度: ${data.progress}%</p>
            <p>状态: ${data.status}</p>
        `;
    } else if (data.type === 'transport') {
        transportInfo.innerHTML = `
            <p>位置: ${data.location}</p>
            <p>状态: ${data.status}</p>
            <p>任务: ${data.task}</p>
        `;
    } else if (data.type === 'material') {
         materialInfo.innerHTML = `
            <p>枸杞: ${data.location}</p>
            <p>包装盒: ${data.status}</p>
        `;
    } else if (data.type === 'inventory') {
        inventoryInfo.innerHTML = `
            <p>枸杞: ${data.location}</p>
            <p>包装盒: ${data.status}</p>
        `;
    }
};

socket.onopen = function() {
    console.log('WebSocket connection established');
};

socket.onerror = function(error) {
    console.error('WebSocket error:', error);
};

socket.onclose = function() {
    console.log('WebSocket connection closed');
};


// 获取按钮元素
const sendButton = document.getElementById('sendCommandButton');

// 绑定点击事件
sendButton.addEventListener('click', () => {
  // 定义要发送的消息（根据STM32协议调整格式）
  const command = "DATA"; // 示例指令（如启动运输）

  // 发送消息到WebSocket服务器
  if (socket.readyState === WebSocket.OPEN) {
    socket.send(command);
    console.log('发送指令:', command);
  } else {
    console.error('WebSocket未连接，无法发送指令');
  }
});
