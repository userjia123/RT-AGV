 const WebSocket = require('ws');
const net = require('net');
const wss = new WebSocket.Server({ port: 8081 });

// 声明全局变量存储STM32的TCP socket
let globalTcpSocket = null;
// ------------------- WebSocket服务器 -------------------
wss.on('connection', (ws) => {
  console.log('WebSocket客户端已连接');
// 监听客户端发送的消息
  ws.on('message', (clientMessage) => {
    console.log('收到客户端消息:', clientMessage.toString());

    // 将消息转发给STM32（需要STM32的TCP socket）
    if (globalTcpSocket) {
      const messageToSend = clientMessage.toString() ; // 添加换行符（根据STM32协议）
      globalTcpSocket.write(messageToSend, (err) => {
        if (err) {
          console.error('转发失败:', err);
        } else {
          console.log('消息已转发到STM32:', messageToSend);
        }
      });
    } else {
      console.error('STM32未连接，无法转发消息');
    }
  });


});

// ------------------- TCP服务器 -------------------
const tcpServer = net.createServer((socket) => {
  console.log('STM32已通过TCP连接');

 // 更新全局变量为当前socket
  globalTcpSocket = socket;

  socket.on('data', (data) => {
    try {
      const rawData = data.toString().trim();
      console.log('收到STM32数据:', rawData);

      // 解析数据并转发给WebSocket客户端
      const message = JSON.parse(rawData);
      wss.clients.forEach((client) => {
        if (client.readyState === WebSocket.OPEN) {
          client.send(JSON.stringify(message));
        }
      });
    } catch (error) {
      console.error('数据处理失败:', error);

    }
  });

  socket.on('close', () => {
    console.log('STM32断开连接');
    globalTcpSocket = null; // 连接断开后重置全局变量
  });
});

// 启动TCP服务器
tcpServer.listen(8080, () => {
  console.log('TCP服务器运行在 port 8080');
  console.log('WebSocket服务器运行在 port 8081');
});