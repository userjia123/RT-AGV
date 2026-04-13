

#!/home/su/miniconda3/envs/ros_drl/bin/python
import sys
import os

# 添加当前脚本所在目录到系统路径 将 scripts 目录加入 Python 路径
script_dir = os.path.dirname(os.path.abspath(__file__))
sys.path.append(script_dir)



# 手动添加conda环境的site-packages路径 - 根据知识库[6]
conda_env_path = "/home/su/miniconda3/envs/ros_drl"
# 根据您的Python版本调整路径（可能是python3.8, python3.9等）
python_version = "python3.8"  # 请根据您的实际版本修改
site_packages_path = os.path.join(conda_env_path, "lib", python_version, "site-packages")

if site_packages_path not in sys.path:
    print(f"添加路径到sys.path: {site_packages_path}")
    sys.path.insert(0, site_packages_path)

# 现在尝试导入torch
try:
    import torch
    print(f"成功导入torch版本: {torch.__version__}")
except ImportError as e:
    print(f"导入torch失败: {e}")
    print("当前sys.path:")
    for p in sys.path:
        print(f"  {p}")
    raise

import rospy
import torch
import torch.nn as nn
import torch.nn.functional as F
from my_planner.srv import srvmsgsResponse, srvmsgs
import os
import sys



path = os.path.abspath(".")
sys.path.insert(0,path + "/src/my_planner/scripts")

from car_srvenv import RealCar


# Create Network
class Actor(nn.Module):
    def __init__(self, state_dim, action_dim):
        super(Actor, self).__init__()
        self.layer_1 = nn.Linear(state_dim, 800)
        self.layer_2 = nn.Linear(800, 600)
        self.layer_3 = nn.Linear(600, action_dim)
        self.tanh = nn.Tanh()

    def forward(self, s):
        s = F.relu(self.layer_1(s))
        s = F.relu(self.layer_2(s))
        a = self.tanh(self.layer_3(s))
        return a

class TD3(object):
    def __init__(self, state_dim, action_dim, model_path):
        self.device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
        self.actor = Actor(state_dim, action_dim).to(self.device)

        #gpu
        # self.actor.load_state_dict(torch.load(model_path))
        #cpu
        self.actor.load_state_dict(torch.load(model_path, map_location=torch.device('cpu')))

        self.actor.eval()  # Set the model to evaluation mode
        self.max_action = 1.0  # Maximum action value (considering tanh output)

    def get_action(self, state):
        state = torch.Tensor(state).to(self.device)
        action = self.actor(state).cpu().data.numpy().flatten()
        action = action.clip(-self.max_action, self.max_action)
        linear_vel = (action[0] + 1) / 2.0  # Scale linear velocity to [0,1]
        angular_vel = action[1]
        
        rospy.loginfo(f"Linear velocity command: {linear_vel}, Angular velocity command: {angular_vel}")

        return linear_vel, angular_vel


def doReq(req):
    state, target_reached, collision, min_laser = car.GetStates(req)
    
    if target_reached:
        print("reached")
        resp1 = srvmsgsResponse(-1, -1)
        return resp1
    elif collision:
        print("collision")
        resp2 = srvmsgsResponse(-1, -1)
        return resp2
    else:
        linear_vel, angular_vel = network.get_action(state)
        vx = linear_vel * 0.3
        wz = -angular_vel * 0.3  # 注意实车角速度和仿真中是反的
        rospy.loginfo("线速度：%.2f，角速度：%.2f", vx, wz)
        resp3 = srvmsgsResponse(vx, wz)
    return resp3


if __name__ == "__main__":
    # 初始化
    environment_dim = 20  # 激光雷达数据
    robot_dim = 4         # 位置、速度
    action_dim = 2        # Linear velocity and angular velocity
    rospy.init_node('my_car')
    car = RealCar(environment_dim)

    # Load TD3 model 相对路径
    script_dir = os.path.dirname(os.path.abspath(__file__))
    model_path = os.path.join(script_dir, "models", "actor.pth")

    # model_path = "/home/jerry/DRL/pytorch_models/TD3_velodyne_actor.pth"
    state_dim = environment_dim + robot_dim  # Laser scan (20) + robot state (4)
    network = TD3(state_dim, action_dim, model_path)

    # 接受请求
    server = rospy.Service("DRLforSpeed", srvmsgs, doReq)
    rospy.loginfo("DRLforSpeed服务器已启动!!!!")
    rospy.spin()
