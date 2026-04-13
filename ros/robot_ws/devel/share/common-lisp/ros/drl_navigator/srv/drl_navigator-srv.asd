
(cl:in-package :asdf)

(defsystem "drl_navigator-srv"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "srvmsgs" :depends-on ("_package_srvmsgs"))
    (:file "_package_srvmsgs" :depends-on ("_package"))
  ))