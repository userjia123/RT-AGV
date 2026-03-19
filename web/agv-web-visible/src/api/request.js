import axios from "axios";
const instance = axios.create({
  baseURL: "http://localhost:3000/api",
  timeout: 10000,
});

instance.interceptors.request.use(
  (config) => {
    const token = localStorage.getItem("token");
    if (token) {
      config.headers.Authorization = `Bearer ${token}`;
    }
    return config;
  },
  (error) => {
    return Promise.reject(error);
  }
);

// 响应拦截器——直接返回 response.data
instance.interceptors.response.use(
  (response) => (response.data ? response.data : response),
  (error) => Promise.reject(error)
);

export default instance;
