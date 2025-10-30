import streamlit as st
import requests

# ESP8266 IP address
ESP_IP = "ESP_IP"
# change this to your ESP IP
CAMERA_URL = "http://IP_WEBCAM_IP/video"  # IP webcam stream

st.set_page_config(page_title="ESP8266 Robot Controller", layout="centered")

st.title("🤖 ESP8266 Robot Controller")
st.write("Control your robot and view live video feed below:")

# Display live video stream
st.markdown(f"<img src='{CAMERA_URL}' width='480'>", unsafe_allow_html=True)

st.divider()

# Control buttons
col1, col2, col3 = st.columns(3)

with col2:
    if st.button("⬆️ Forward"):
        requests.get(f"{ESP_IP}/F")
        st.toast("Moving Forward")

with col1:
    if st.button("⬅️ Left"):
        requests.get(f"{ESP_IP}/L")
        st.toast("Turning Left")

with col3:
    if st.button("➡️ Right"):
        requests.get(f"{ESP_IP}/R")
        st.toast("Turning Right")

colb1, colb2, colb3 = st.columns(3)

with colb2:
    if st.button("⬇️ Backward"):
        requests.get(f"{ESP_IP}/B")
        st.toast("Moving Backward")

with colb1:
    if st.button("⏹️ Stop"):
        requests.get(f"{ESP_IP}/S")
        st.toast("Stopped")

st.divider()
st.info("Click the buttons above to control your ESP8266 robot.")
