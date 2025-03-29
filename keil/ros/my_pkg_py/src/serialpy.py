#!/usr/bin/env python3
import rospy
import socket
import serial
from std_msgs.msg import String

def main():
    rospy.init_node('simple_wifi_receiver', anonymous=True)
    pub = rospy.Publisher('received_data', String, queue_size=10)

    # 创建TCP服务器（监听端口8080）
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    
    server_socket.bind(('0.0.0.0', 8080))
    server_socket.listen(1)
    print("等待STM32连接...")

    # 接受客户端连接
    client_socket, client_address = server_socket.accept()
    print(f"连接成功！客户端地址：{client_address}")

    # 配置串口参数（需根据实际修改）
    usb0_port = "/dev/ttyUSB1"   # USB0的串口路径
    baudrate = 115200            # 波特率
    timeout = 0.1                # 读取超时

    # 打开串口
    ser = serial.Serial(usb0_port, baudrate, timeout=timeout)

    while not rospy.is_shutdown():
        try:
            data = client_socket.recv(1024).decode('utf-8').strip()
            if data:
                print(f"接收到数据: {data}")
                pub.publish(data)
                
                # 发送到USB0串口
                ser.write(data.encode('utf-8') + b'\n')  # 添加换行符作为结束标志
                rospy.loginfo(f"通过串口{usb0_port}发送成功")

                # 发送ACK回STM32
                client_socket.send(b'OK')
                rospy.loginfo("已发送响应: OK")

        except Exception as e:
            rospy.logerr(f"通信错误: {str(e)}")
            break

    client_socket.close()
    server_socket.close()
    ser.close()

if __name__ == '__main__':
    try:
        main()
    except rospy.ROSInterruptException:
        pass