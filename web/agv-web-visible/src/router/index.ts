// router/index.ts
import { createRouter, createWebHistory, RouteRecordRaw } from "vue-router";
import EditPgmConfig from "@/views/EditPgmConfig.vue";
import EditPgmMap from "@/views/EditPgmMap.vue";
import EditSolution from "@/views/EditSolution.vue";

import RosMapView from "@/views/RosMapView.vue";
import PatrolLogView from "@/views/PatrolLogView.vue";

import Login from "@/views/Login.vue";

const routes: Array<RouteRecordRaw> = [
  // ↓ 新增登录路由
  {
    path: "/login",
    name: "login",
    component: Login,
    meta: { requiresAuth: false },
  },

  {
    path: "/",
    name: "editPgmMap",
    component: EditPgmMap,
  },
  {
    path: "/editPgmConfig",
    name: "editPgmConfig",
    component: EditPgmConfig,
  },
  {
    path: "/models",
    name: "models",
    component: () => import("@/views/ModelPreview.vue"),
  },
  {
    path: "/editSolution",
    name: "editSolution",
    component: EditSolution,
  },

  {
    path: "/rosmap",
    name: "rosMap",
    component: RosMapView,
    meta: { requiresAuth: true },
  },
  {
    path: "/patrol-logs",
    name: "patrolLogs",
    component: PatrolLogView,
    meta: { requiresAuth: true },
  },
];

// 创建路由实例
const router = createRouter({
  history: createWebHistory(),
  routes,
});

// ↓ 新增路由守卫
router.beforeEach((to, _from, next) => {
  const isLoggedIn = localStorage.getItem("isLoggedIn") === "true";

  if (to.meta.requiresAuth && !isLoggedIn) {
    // 未登录，强制跳登录页
    next({ name: "login" });
  } else if (to.name === "login" && isLoggedIn) {
    // 已登录时访问登录页，直接进主页
    next({ name: "editPgmMap" });
  } else {
    next();
  }
});

export default router;
