;; Auto-generated. Do not edit!


(when (boundp 'drl_navigator::srvmsgs)
  (if (not (find-package "DRL_NAVIGATOR"))
    (make-package "DRL_NAVIGATOR"))
  (shadow 'srvmsgs (find-package "DRL_NAVIGATOR")))
(unless (find-package "DRL_NAVIGATOR::SRVMSGS")
  (make-package "DRL_NAVIGATOR::SRVMSGS"))
(unless (find-package "DRL_NAVIGATOR::SRVMSGSREQUEST")
  (make-package "DRL_NAVIGATOR::SRVMSGSREQUEST"))
(unless (find-package "DRL_NAVIGATOR::SRVMSGSRESPONSE")
  (make-package "DRL_NAVIGATOR::SRVMSGSRESPONSE"))

(in-package "ROS")





(defclass drl_navigator::srvmsgsRequest
  :super ros::object
  :slots (_goal_x _goal_y ))

(defmethod drl_navigator::srvmsgsRequest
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

(defclass drl_navigator::srvmsgsResponse
  :super ros::object
  :slots (_vx _wz ))

(defmethod drl_navigator::srvmsgsResponse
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

(defclass drl_navigator::srvmsgs
  :super ros::object
  :slots ())

(setf (get drl_navigator::srvmsgs :md5sum-) "c7bae5fd5c0d2050eed7be7fd23668ae")
(setf (get drl_navigator::srvmsgs :datatype-) "drl_navigator/srvmsgs")
(setf (get drl_navigator::srvmsgs :request) drl_navigator::srvmsgsRequest)
(setf (get drl_navigator::srvmsgs :response) drl_navigator::srvmsgsResponse)

(defmethod drl_navigator::srvmsgsRequest
  (:response () (instance drl_navigator::srvmsgsResponse :init)))

(setf (get drl_navigator::srvmsgsRequest :md5sum-) "c7bae5fd5c0d2050eed7be7fd23668ae")
(setf (get drl_navigator::srvmsgsRequest :datatype-) "drl_navigator/srvmsgsRequest")
(setf (get drl_navigator::srvmsgsRequest :definition-)
      "# 客户端请求时发送的两个数字
float64 goal_x
float64 goal_y
---
# 服务器响应发送的数据
float64 vx
float64 wz
")

(setf (get drl_navigator::srvmsgsResponse :md5sum-) "c7bae5fd5c0d2050eed7be7fd23668ae")
(setf (get drl_navigator::srvmsgsResponse :datatype-) "drl_navigator/srvmsgsResponse")
(setf (get drl_navigator::srvmsgsResponse :definition-)
      "# 客户端请求时发送的两个数字
float64 goal_x
float64 goal_y
---
# 服务器响应发送的数据
float64 vx
float64 wz
")



(provide :drl_navigator/srvmsgs "c7bae5fd5c0d2050eed7be7fd23668ae")


