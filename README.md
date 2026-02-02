# 🔐 MQTT Secure Payment System

A secure IoT payment gateway integrating ESP32, MQTT, and Razorpay for real-time payment processing and device control.

## 📋 Project Overview

This project implements a secure payment system for IoT devices (e.g., vending machines, smart dispensers) using:
- **ESP32** microcontroller for hardware control
- **MQTT** protocol for real-time communication
- **Razorpay** payment gateway integration
- **Node.js/Express** backend server
- **PostgreSQL** database for transaction logging
- **Web dashboard** for monitoring and control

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

- ✅ Secure MQTT communication with TLS/SSL
- ✅ Real-time payment verification via Razorpay webhooks
- ✅ ESP32 device control through MQTT
- ✅ Admin dashboard for monitoring
- ✅ Transaction logging in PostgreSQL
- ✅ WebSocket support for live updates
- ✅ Responsive web interface

## 📁 Project Structure

```
.
├── backend/
│   ├── api/
│   │   └── index.js          # Main backend server
│   ├── app/
│   │   └── index.js          # Alternative server entry
│   ├── package.json
│   ├── vercel.json
│   └── .env.example          # Environment template
├── frontend/
│   ├── index.html            # Main web interface
│   ├── admin-dashboard.html  # Admin panel
│   ├── script.js             # Frontend logic
│   ├── admin.js              # Admin panel logic
│   └── style.css             # Styling
├── MQTT_Secure_INO_V01/
│   └── MQTT_Secure_INO_V01 demo.ino  # ESP32 firmware
└── README.md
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

### Prerequisites
- Node.js (v14 or higher)
- PostgreSQL database (or Neon.tech account)
- Razorpay account
- HiveMQ Cloud account (or any MQTT broker)
- Arduino IDE with ESP32 board support

### Backend Setup

1. **Clone the repository**
   ```bash
   git clone <your-repo-url>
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
   nano .env
   ```

   Required variables:
   - `DATABASE_URL` - PostgreSQL connection string
   - `RAZORPAY_WEBHOOK_SECRET` - Your Razorpay webhook secret
   - `MQTT_HOST`, `MQTT_USER`, `MQTT_PASS` - MQTT broker credentials

4. **Start the backend server**
   ```bash
   npm start
   ```
   Server will run on `http://localhost:3000`

### Frontend Setup

1. **Update configuration**
   - Edit `frontend/script.js`
   - Update MQTT broker details (lines 3-10)
   - Update backend URL (line 19-21)
   - **⚠️ Use environment variables for credentials in production**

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

**Your Name**
- GitHub: [@yourusername](https://github.com/yourusername)
- Project Link: [https://github.com/yourusername/mqtt-secure-payment-system](https://github.com/yourusername/mqtt-secure-payment-system)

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
