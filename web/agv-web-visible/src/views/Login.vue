<template>
  <div class="login-wrapper" :style="bgStyle">
    <div class="login-container">
      <div class="login-header">
        <h1>杞航-管理系统</h1>
        <p>请登录以访问系统</p>
      </div>
      <a-form :model="form" @submit="handleSubmit">
        <a-form-item field="username" label="用户名">
          <a-input
            v-model="form.username"
            placeholder="请输入用户名"
            allow-clear
          />
        </a-form-item>
        <a-form-item field="password" label="密码">
          <a-input-password v-model="form.password" placeholder="请输入密码" />
        </a-form-item>
        <a-alert
          v-if="errorMsg"
          type="error"
          :content="errorMsg"
          style="margin-bottom: 16px"
        />
        <a-button type="primary" html-type="submit" long :loading="loading">
          登录
        </a-button>
      </a-form>
      <div class="footer">© 2025 仓库管理系统</div>
    </div>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref } from "vue";
import { useRouter } from "vue-router";

export default defineComponent({
  name: "UserLogin",
  setup() {
    const router = useRouter();
    const form = ref({ username: "", password: "" });
    const errorMsg = ref("");
    const loading = ref(false);

    const handleSubmit = () => {
      const { username, password } = form.value;
      errorMsg.value = "";
      loading.value = true;

      setTimeout(() => {
        if (
          (username === "admin" && password === "admin123") ||
          (username === "user" && password === "user123")
        ) {
          localStorage.setItem("isLoggedIn", "true");
          localStorage.setItem("username", username);
          router.push({ name: "editPgmMap" });
        } else {
          errorMsg.value = "用户名或密码错误";
          form.value.password = "";
        }
        loading.value = false;
      }, 500);
    };

    const bgStyle = {
      background: `linear-gradient(rgba(0, 0, 0, 0.3), rgba(0, 0, 0, 0.3)),
    url('/img/gif1.gif') no-repeat center center fixed`,
      backgroundSize: "cover",
    };
    return { form, errorMsg, loading, handleSubmit, bgStyle };
  },
});
</script>

<style scoped lang="less">
.login-wrapper {
  width: 100%;
  height: 100vh;
  display: flex;
  justify-content: center;
  align-items: center;
}

.login-container {
  background: rgba(255, 255, 255, 0.85);
  border-radius: 15px;
  padding: 40px;
  width: 100%;
  max-width: 400px;
  box-shadow: 0 15px 35px rgba(0, 0, 0, 0.2);
  backdrop-filter: blur(5px);
}

.login-header {
  text-align: center;
  margin-bottom: 30px;

  h1 {
    color: #333;
    font-size: 2em;
    margin-bottom: 10px;
  }

  p {
    color: #666;
  }
}

.footer {
  text-align: center;
  margin-top: 20px;
  color: #666;
  font-size: 14px;
}
</style>
