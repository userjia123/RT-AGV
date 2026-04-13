;; Auto-generated. Do not edit!


(when (boundp 'my_planner::srvmsgs)
  (if (not (find-package "MY_PLANNER"))
    (make-package "MY_PLANNER"))
  (shadow 'srvmsgs (find-package "MY_PLANNER")))
(unless (find-package "MY_PLANNER::SRVMSGS")
  (make-package "MY_PLANNER::SRVMSGS"))
(unless (find-package "MY_PLANNER::SRVMSGSREQUEST")
  (make-package "MY_PLANNER::SRVMSGSREQUEST"))
(unless (find-package "MY_PLANNER::SRVMSGSRESPONSE")
  (make-package "MY_PLANNER::SRVMSGSRESPONSE"))

(in-package "ROS")





(defclass my_planner::srvmsgsRequest
  :super ros::object
  :slots (_goal_x _goal_y ))

(defmethod my_planner::srvmsgsRequest
  (:init
   (&key
    ((:goal_x __goal_x) 0.0)
    ((:goal_y __goal_y) 0.0)
    )
   (send-super :init)
   (setq _goal_x (float __goal_x))
   (setq _goal_y (float __goal_y))
   self)
  (:goal_x
   (&optional __goal_x)
   (if __goal_x (setq _goal_x __goal_x)) _goal_x)
  (:goal_y
   (&optional __goal_y)
   (if __goal_y (setq _goal_y __goal_y)) _goal_y)
  (:serialization-length
   ()
   (+
    ;; float64 _goal_x
    8
    ;; float64 _goal_y
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64 _goal_x
       (sys::poke _goal_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _goal_y
       (sys::poke _goal_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64 _goal_x
     (setq _goal_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _goal_y
     (setq _goal_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(defclass my_planner::srvmsgsResponse
  :super ros::object
  :slots (_vx _wz ))

(defmethod my_planner::srvmsgsResponse
  (:init
   (&key
    ((:vx __vx) 0.0)
    ((:wz __wz) 0.0)
    )
   (send-super :init)
   (setq _vx (float __vx))
   (setq _wz (float __wz))
   self)
  (:vx
   (&optional __vx)
   (if __vx (setq _vx __vx)) _vx)
  (:wz
   (&optional __wz)
   (if __wz (setq _wz __wz)) _wz)
  (:serialization-length
   ()
   (+
    ;; float64 _vx
    8
    ;; float64 _wz
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64 _vx
       (sys::poke _vx (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _wz
       (sys::poke _wz (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64 _vx
     (setq _vx (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _wz
     (setq _wz (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(defclass my_planner::srvmsgs
  :super ros::object
  :slots ())

(setf (get my_planner::srvmsgs :md5sum-) "c7bae5fd5c0d2050eed7be7fd23668ae")
(setf (get my_planner::srvmsgs :datatype-) "my_planner/srvmsgs")
(setf (get my_planner::srvmsgs :request) my_planner::srvmsgsRequest)
(setf (get my_planner::srvmsgs :response) my_planner::srvmsgsResponse)

(defmethod my_planner::srvmsgsRequest
  (:response () (instance my_planner::srvmsgsResponse :init)))

(setf (get my_planner::srvmsgsRequest :md5sum-) "c7bae5fd5c0d2050eed7be7fd23668ae")
(setf (get my_planner::srvmsgsRequest :datatype-) "my_planner/srvmsgsRequest")
(setf (get my_planner::srvmsgsRequest :definition-)
      "# 客户端请求时发送的两个数字
float64 goal_x
float64 goal_y
---
# 服务器响应发送的数据
float64 vx
float64 wz
")

(setf (get my_planner::srvmsgsResponse :md5sum-) "c7bae5fd5c0d2050eed7be7fd23668ae")
(setf (get my_planner::srvmsgsResponse :datatype-) "my_planner/srvmsgsResponse")
(setf (get my_planner::srvmsgsResponse :definition-)
      "# 客户端请求时发送的两个数字
float64 goal_x
float64 goal_y
---
# 服务器响应发送的数据
float64 vx
float64 wz
")



(provide :my_planner/srvmsgs "c7bae5fd5c0d2050eed7be7fd23668ae")


