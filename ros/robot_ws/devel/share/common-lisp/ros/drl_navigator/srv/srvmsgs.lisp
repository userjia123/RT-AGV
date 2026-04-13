; Auto-generated. Do not edit!


(cl:in-package drl_navigator-srv)


;//! \htmlinclude srvmsgs-request.msg.html

(cl:defclass <srvmsgs-request> (roslisp-msg-protocol:ros-message)
  ((goal_x
    :reader goal_x
    :initarg :goal_x
    :type cl:float
    :initform 0.0)
   (goal_y
    :reader goal_y
    :initarg :goal_y
    :type cl:float
    :initform 0.0))
)

(cl:defclass srvmsgs-request (<srvmsgs-request>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <srvmsgs-request>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'srvmsgs-request)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name drl_navigator-srv:<srvmsgs-request> is deprecated: use drl_navigator-srv:srvmsgs-request instead.")))

(cl:ensure-generic-function 'goal_x-val :lambda-list '(m))
(cl:defmethod goal_x-val ((m <srvmsgs-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader drl_navigator-srv:goal_x-val is deprecated.  Use drl_navigator-srv:goal_x instead.")
  (goal_x m))

(cl:ensure-generic-function 'goal_y-val :lambda-list '(m))
(cl:defmethod goal_y-val ((m <srvmsgs-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader drl_navigator-srv:goal_y-val is deprecated.  Use drl_navigator-srv:goal_y instead.")
  (goal_y m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <srvmsgs-request>) ostream)
  "Serializes a message object of type '<srvmsgs-request>"
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'goal_x))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'goal_y))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <srvmsgs-request>) istream)
  "Deserializes a message object of type '<srvmsgs-request>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'goal_x) (roslisp-utils:decode-double-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'goal_y) (roslisp-utils:decode-double-float-bits bits)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<srvmsgs-request>)))
  "Returns string type for a service object of type '<srvmsgs-request>"
  "drl_navigator/srvmsgsRequest")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'srvmsgs-request)))
  "Returns string type for a service object of type 'srvmsgs-request"
  "drl_navigator/srvmsgsRequest")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<srvmsgs-request>)))
  "Returns md5sum for a message object of type '<srvmsgs-request>"
  "c7bae5fd5c0d2050eed7be7fd23668ae")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'srvmsgs-request)))
  "Returns md5sum for a message object of type 'srvmsgs-request"
  "c7bae5fd5c0d2050eed7be7fd23668ae")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<srvmsgs-request>)))
  "Returns full string definition for message of type '<srvmsgs-request>"
  (cl:format cl:nil "# 客户端请求时发送的两个数字~%float64 goal_x~%float64 goal_y~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'srvmsgs-request)))
  "Returns full string definition for message of type 'srvmsgs-request"
  (cl:format cl:nil "# 客户端请求时发送的两个数字~%float64 goal_x~%float64 goal_y~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <srvmsgs-request>))
  (cl:+ 0
     8
     8
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <srvmsgs-request>))
  "Converts a ROS message object to a list"
  (cl:list 'srvmsgs-request
    (cl:cons ':goal_x (goal_x msg))
    (cl:cons ':goal_y (goal_y msg))
))
;//! \htmlinclude srvmsgs-response.msg.html

(cl:defclass <srvmsgs-response> (roslisp-msg-protocol:ros-message)
  ((vx
    :reader vx
    :initarg :vx
    :type cl:float
    :initform 0.0)
   (wz
    :reader wz
    :initarg :wz
    :type cl:float
    :initform 0.0))
)

(cl:defclass srvmsgs-response (<srvmsgs-response>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <srvmsgs-response>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'srvmsgs-response)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name drl_navigator-srv:<srvmsgs-response> is deprecated: use drl_navigator-srv:srvmsgs-response instead.")))

(cl:ensure-generic-function 'vx-val :lambda-list '(m))
(cl:defmethod vx-val ((m <srvmsgs-response>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader drl_navigator-srv:vx-val is deprecated.  Use drl_navigator-srv:vx instead.")
  (vx m))

(cl:ensure-generic-function 'wz-val :lambda-list '(m))
(cl:defmethod wz-val ((m <srvmsgs-response>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader drl_navigator-srv:wz-val is deprecated.  Use drl_navigator-srv:wz instead.")
  (wz m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <srvmsgs-response>) ostream)
  "Serializes a message object of type '<srvmsgs-response>"
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'vx))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'wz))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <srvmsgs-response>) istream)
  "Deserializes a message object of type '<srvmsgs-response>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'vx) (roslisp-utils:decode-double-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'wz) (roslisp-utils:decode-double-float-bits bits)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<srvmsgs-response>)))
  "Returns string type for a service object of type '<srvmsgs-response>"
  "drl_navigator/srvmsgsResponse")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'srvmsgs-response)))
  "Returns string type for a service object of type 'srvmsgs-response"
  "drl_navigator/srvmsgsResponse")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<srvmsgs-response>)))
  "Returns md5sum for a message object of type '<srvmsgs-response>"
  "c7bae5fd5c0d2050eed7be7fd23668ae")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'srvmsgs-response)))
  "Returns md5sum for a message object of type 'srvmsgs-response"
  "c7bae5fd5c0d2050eed7be7fd23668ae")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<srvmsgs-response>)))
  "Returns full string definition for message of type '<srvmsgs-response>"
  (cl:format cl:nil "# 服务器响应发送的数据~%float64 vx~%float64 wz~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'srvmsgs-response)))
  "Returns full string definition for message of type 'srvmsgs-response"
  (cl:format cl:nil "# 服务器响应发送的数据~%float64 vx~%float64 wz~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <srvmsgs-response>))
  (cl:+ 0
     8
     8
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <srvmsgs-response>))
  "Converts a ROS message object to a list"
  (cl:list 'srvmsgs-response
    (cl:cons ':vx (vx msg))
    (cl:cons ':wz (wz msg))
))
(cl:defmethod roslisp-msg-protocol:service-request-type ((msg (cl:eql 'srvmsgs)))
  'srvmsgs-request)
(cl:defmethod roslisp-msg-protocol:service-response-type ((msg (cl:eql 'srvmsgs)))
  'srvmsgs-response)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'srvmsgs)))
  "Returns string type for a service object of type '<srvmsgs>"
  "drl_navigator/srvmsgs")