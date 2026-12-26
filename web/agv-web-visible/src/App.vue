<template>
  <div id="app">
    <!-- 登录页不显示侧边菜单 -->
    <div v-if="!isLoginPage" class="menu-demo">
      <a-button
        :style="{
          padding: '0 12px',
          height: '30px',
          lineHeight: '30px',
          marginBottom: '4px',
        }"
        type="primary"
        @click="toggleCollapse"
      >
        <icon-menu-unfold v-if="collapsed" />
        <icon-menu-fold v-else />
      </a-button>
      <a-menu
        :style="{ width: '200px', borderRadius: '4px' }"
        theme="light"
        :collapsed="collapsed"
        :default-open-keys="['0']"
        :selected-keys="[String(route.name)]"
        @menu-item-click="handleMenuClick"
      >
        <a-sub-menu key="0">
          <template #icon><icon-apps /></template>
          <template #title>场景方案生成</template>
          <a-menu-item key="editPgmMap">地图编辑</a-menu-item>
          <a-menu-item key="editPgmConfig">场景编辑</a-menu-item>
          <a-menu-item key="editSolution">方案管理</a-menu-item>
          <a-menu-item key="models">模型预览</a-menu-item>
        </a-sub-menu>

        <a-sub-menu key="1">
          <template #icon><icon-robot /></template>
          <template #title>ROS控制</template>
          <a-menu-item key="rosMap">地图与导航</a-menu-item>
          <a-menu-item key="patrolLogs">运行日志</a-menu-item>
        </a-sub-menu>
      </a-menu>

      <!-- 退出登录 -->
      <a-button
        :style="{ marginTop: '12px', width: '100%' }"
        status="danger"
        @click="handleLogout"
      >
        退出登录
      </a-button>
    </div>

    <main class="app-body">
      <keep-alive include="RosMapView">
        <router-view />
      </keep-alive>
    </main>
  </div>
</template>

<script lang="ts" setup>
import { ref, computed } from "vue";
import { useRouter, useRoute } from "vue-router";
import {
  IconMenuFold,
  IconMenuUnfold,
  IconApps,
  IconRobot,
} from "@arco-design/web-vue/es/icon";

const router = useRouter();
const route = useRoute();

const collapsed = ref(false);
const isLoginPage = computed(() => route.name === "login"); // ← 判断是否登录页

const toggleCollapse = () => {
  collapsed.value = !collapsed.value;
};

const handleMenuClick = (key: string) => {
  router.push({ name: key });
};

// 退出登录
const handleLogout = () => {
  localStorage.removeItem("isLoggedIn");
  localStorage.removeItem("username");
  router.push({ name: "login" });
};
</script>

<style scoped lang="less">
#app {
  width: 100%;
  height: 100vh;
  display: flex;
  flex-direction: row;

  .menu-demo {
    padding: 8px;
    display: flex;
    flex-direction: column;
    border-right: 1px solid #e5e6e7;
  }

  .app-body {
    flex: 1;
    min-width: 0;
  }
}
</style>
