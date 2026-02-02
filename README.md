# 🔐 MQTT Secure Payment System

[![License: ISC](https://img.shields.io/badge/License-ISC-blue.svg)](https://opensource.org/licenses/ISC)
[![Node.js](https://img.shields.io/badge/Node.js-v14+-green.svg)](https://nodejs.org/)
[![ESP32](https://img.shields.io/badge/ESP32-Compatible-red.svg)](https://www.espressif.com/en/products/socs/esp32)

A production-ready IoT payment gateway integrating ESP32 microcontrollers, MQTT protocol, and Razorpay payment processing for secure real-time transactions and device control.

## 📋 Project Overview

This system enables secure payment processing for IoT devices such as vending machines, smart lockers, and automated dispensers. Built with industry-standard security practices and real-time communication protocols.

**Key Components:**
- **ESP32** - Microcontroller for hardware interface and control
- **MQTT (TLS/SSL)** - Secure real-time bidirectional communication
- **Razorpay** - Payment gateway with webhook integration
- **Node.js/Express** - RESTful API backend
- **PostgreSQL** - Transaction database (Neon.tech cloud)
- **Responsive Web Dashboard** - User and admin interfaces

## 🏗️ Architecture

```
┌─────────────┐      MQTT over TLS      ┌──────────────┐
│   ESP32     │ ◄──────────────────────► │  HiveMQ      │
│  (Device)   │                          │   Cloud      │
└─────────────┘                          └──────────────┘
                                                ▲
                                                │
                                                ▼
┌─────────────┐      WebSocket/API      ┌──────────────┐
│  Frontend   │ ◄──────────────────────► │   Backend    │
│   (HTML)    │                          │   (Node.js)  │
└─────────────┘                          └──────────────┘
                                                │
                    ┌───────────────────────────┼──────────────┐
                    ▼                           ▼              ▼
              ┌──────────┐              ┌──────────┐    ┌──────────┐
              │ Razorpay │              │PostgreSQL│    │   MQTT   │
              │  (API)   │              │   (DB)   │    │  Client  │
              └──────────┘              └──────────┘    └──────────┘
```

## 🚀 Features

- ✅ **Secure Communication** - TLS/SSL encrypted MQTT protocol
- ✅ **Real-time Processing** - Instant payment verification via Razorpay webhooks
- ✅ **Remote Control** - ESP32 device management through MQTT
- ✅ **Admin Dashboard** - Real-time monitoring and transaction management
- ✅ **Transaction Logging** - Complete audit trail in PostgreSQL
- ✅ **WebSocket Support** - Live updates without polling
- ✅ **Responsive Design** - Mobile-friendly user interfaces
- ✅ **Scalable Architecture** - Cloud-ready deployment on Vercel

## 📁 Project Structure

```
.
├── backend/                   # Node.js backend server
│   ├── api/
│   │   └── index.js          # Main API server with MQTT & Razorpay
│   ├── app/
│   │   └── index.js          # Simplified payment webhook server
│   ├── package.json          # Dependencies and scripts
│   ├── vercel.json           # Vercel deployment config
│   └── .env.example          # Environment variables template
├── frontend/                  # Web interface
│   ├── index.html            # User payment interface
│   ├── admin-dashboard.html  # Admin monitoring panel
│   ├── style.css             # Responsive styling
│   └── config.template.js    # Configuration template
├── MQTT_Secure_INO_V01/      # ESP32 firmware (not in repo)
│   └── demo.ino              # Arduino code for ESP32
├── .gitignore                # Protected files (credentials)
├── SECURITY.md               # Security guidelines
└── README.md                 # Project documentation
```

## 🛠️ Technologies Used

### Backend
- Node.js & Express
- MQTT.js (MQTT client)
- PostgreSQL (Neon.tech)
- Razorpay API
- Dotenv for configuration

### Frontend
- HTML5, CSS3, JavaScript
- Paho MQTT client for WebSocket
- Responsive design

### Hardware
- ESP32 Development Board
- PubSubClient library
- WiFi secure connection
- HiveMQ Cloud MQTT broker

## 📦 Installation & Setup

> **⚠️ Important:** This repository does not contain sensitive credentials. You'll need to configure your own API keys, database credentials, and MQTT broker settings using the provided templates.

### Prerequisites
- Node.js (v14 or higher)
- PostgreSQL database (or Neon.tech account)
- Razorpay account (for payment processing)
- HiveMQ Cloud account (or any MQTT broker)
- Arduino IDE with ESP32 board support

### Backend Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/ss41max/mqtt-secure-payment-system.git
   cd mqtt-secure-payment-system
   ```

2. **Install backend dependencies**
   ```bash
   cd backend
   npm install
   ```

3. **Configure environment variables**
   ```bash
   # Copy the example file
   cp .env.example .env
   
   # Edit .env with your credentials
   ```

   Required variables:
   - `DATABASE_URL` - PostgreSQL connection string (from Neon.tech or your DB)
   - `RAZORPAY_WEBHOOK_SECRET` - Your Razorpay webhook secret
   - `MQTT_BROKER` - MQTT broker URL (e.g., mqtts://your-broker.hivemq.cloud:8883)
   - `MQTT_USER` - MQTT username
   - `MQTT_PASS` - MQTT password

4. **Start the backend server**
   ```bash
   npm start
   ```
   Server will run on `http://localhost:3000`

### Frontend Setup

1. **Configure MQTT and backend settings**
   - Create `frontend/script.js` and `frontend/admin.js` from templates
   - Update MQTT broker details
   - Update backend URL
   - Add your MQTT credentials

2. **Serve the frontend**
   ```bash
   # Using Python
   cd frontend
   python -m http.server 8000
   
   # Or use any static file server
   npx serve
   ```

3. **Access the application**
   - User Interface: `http://localhost:8000/index.html`
   - Admin Panel: `http://localhost:8000/admin-dashboard.html`

### ESP32 Setup

1. **Install Arduino IDE and ESP32 board support**
   - Install Arduino IDE
   - Add ESP32 board manager URL
   - Install ESP32 board package

2. **Install required libraries**
   - WiFi (built-in)
   - PubSubClient
   - WiFiClientSecure

3. **Configure the firmware**
   - Open `MQTT_Secure_INO_V01 demo.ino`
   - Update WiFi credentials (lines 17-18)
   - Update MQTT broker settings (lines 21-25)
   - **⚠️ Never commit files with real credentials**

4. **Upload to ESP32**
   - Select correct board and port
   - Compile and upload

## 🔐 Security Best Practices

### ⚠️ IMPORTANT: Credential Management

**NEVER commit sensitive data to GitHub!**

- Use `.env` files for all secrets (already in `.gitignore`)
- Use `.env.example` as a template
- Store credentials in environment variables
- Use separate credentials for development and production

### Required Changes Before Public Deployment:

1. **Remove hardcoded credentials from:**
   - `frontend/script.js` (MQTT credentials)
   - `MQTT_Secure_INO_V01 demo.ino` (WiFi & MQTT credentials)

2. **Use environment variables instead:**
   ```javascript
   // Example: Load from config endpoint
   const mqttConfig = await fetch('/api/config').then(r => r.json());
   ```

3. **Implement proper authentication:**
   - Add user authentication
   - Secure admin panel
   - Implement API key authentication

## 🌐 Deployment

### Backend (Vercel)

1. **Install Vercel CLI**
   ```bash
   npm i -g vercel
   ```

2. **Deploy**
   ```bash
   cd backend
   vercel
   ```

3. **Set environment variables in Vercel dashboard**

### Frontend

Deploy to:
- Vercel
- Netlify
- GitHub Pages
- Any static hosting

### Database

- PostgreSQL on Neon.tech (already configured)
- Or use Supabase, Railway, etc.

## 📊 API Endpoints

### Backend API

- `GET /` - Health check
- `POST /webhook` - Razorpay payment webhook
- `GET /latest-payment` - Get latest payment info
- `GET /admin/get-transactions` - Fetch all transactions
- `POST /admin/delete-transaction/:id` - Delete specific transaction

## 🧪 Testing

1. **Test MQTT connection**
   - Use MQTT.fx or MQTT Explorer
   - Connect to your broker
   - Publish test messages

2. **Test payment flow**
   - Use Razorpay test mode
   - Create test payment
   - Verify webhook delivery

3. **Test ESP32**
   - Open Serial Monitor
   - Check WiFi connection
   - Verify MQTT connection

## 🤝 Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Push to the branch
5. Open a Pull Request

## 📄 License

This project is licensed under the ISC License.

## 👨‍💻 Author

**Shivam**
- GitHub: [@ss41max](https://github.com/ss41max)
- Project Link: [https://github.com/ss41max/mqtt-secure-payment-system](https://github.com/ss41max/mqtt-secure-payment-system)

## 🙏 Acknowledgments

- HiveMQ for MQTT broker
- Razorpay for payment gateway
- Neon.tech for PostgreSQL hosting
- ESP32 community

## 📞 Support

For issues and questions:
- Open an issue on GitHub
- Check existing documentation
- Review code comments

---

**⚠️ Security Notice:** This is an educational project. For production use, implement proper security measures, authentication, and follow industry best practices.
