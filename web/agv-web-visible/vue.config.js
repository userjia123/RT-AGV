const { defineConfig } = require("@vue/cli-service");
module.exports = defineConfig({
  transpileDependencies: true,
  devServer: {
    port: 8080,
    host: "0.0.0.0",
    proxy: {
      // 以 /api 开头的请求全部走代理
      "/api": {
        target: "http://82.157.11.168:11088", // 远程后台
        changeOrigin: true, // 把 Host 头改成目标地址
        //pathRewrite: { "^/api": "" }, // 可选：去掉前缀
        onProxyReq: (proxyReq, req, res) => {
          // 打印一下浏览器传过来的头
          console.log("[Proxy] Authorization:", req.headers.authorization);
        },
      },
    },
  },
  chainWebpack: (config) => {
    config.module
      .rule("ts")
      .use("ts-loader")
      .tap((options) => {
        options.transpileOnly = true;
        return options;
      });
  },
});
