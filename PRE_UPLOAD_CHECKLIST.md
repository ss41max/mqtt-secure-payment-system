# ✅ PRE-UPLOAD SECURITY CHECKLIST

## Before Uploading to GitHub - MANDATORY CHECKS

### Critical Security Items

- [ ] **1. Verify .env is in .gitignore**
  - Location: `.gitignore` (line 2)
  - Status: ✅ Already added

- [ ] **2. Check .env file is NOT staged**
  - Run: `git status`
  - Ensure `backend/.env` is NOT listed
  - If listed, it means .gitignore is not working

- [ ] **3. Review these files for hardcoded credentials:**

#### 🔴 HIGH PRIORITY - Contains Real Credentials

**File: `frontend/script.js`**
- [ ] Line 3: `mqttHost` - Replace with placeholder or "your-broker-here.com"
- [ ] Line 9: `mqttUser` - Replace with "YOUR_MQTT_USERNAME"
- [ ] Line 10: `mqttPass` - Replace with "YOUR_MQTT_PASSWORD"
- [ ] Line 20: `BACKEND_URL` - Replace actual Vercel URL with placeholder

**File: `frontend/admin.js`**
- [ ] Check for any hardcoded credentials or API URLs
- [ ] Replace with placeholders

**File: `backend/api/index.js`**
- [ ] Line 17: MQTT password fallback - Replace "ESP@mqtt123" with "YOUR_MQTT_PASS"
- [ ] Line 35: MQTT password - Replace with "YOUR_MQTT_PASS"
- [ ] Line 75: Razorpay secret fallback - Replace "Shivam@8874" with "YOUR_SECRET"

**File: `backend/app/index.js`**
- [ ] Line 12: Razorpay secret fallback - Replace "dfv@8874" with "YOUR_SECRET"

**File: `MQTT_Secure_INO_V01/MQTT_Secure_INO_V01 demo.ino`**
- [ ] Line 17: WiFi SSID - Replace with "YOUR_WIFI_SSID"
- [ ] Line 18: WiFi Password - Replace with "YOUR_WIFI_PASSWORD"
- [ ] Line 22: MQTT Host - Can keep or replace
- [ ] Line 24: MQTT User - Replace with "YOUR_MQTT_USER"
- [ ] Line 25: MQTT Pass - Replace with "YOUR_MQTT_PASS"

---

## Quick Fix Commands

### Option 1: Manually Edit Files
Open each file above and replace credentials with placeholders.

### Option 2: Use Find & Replace
In VS Code:
1. Press `Ctrl+Shift+H` (Find and Replace in Files)
2. Search for actual credentials
3. Replace with placeholders

---

## Test Before Upload

```bash
# 1. Check what will be committed
git status

# 2. See changes that will be committed
git diff

# 3. Check if .env is ignored
git check-ignore backend/.env
# Should output: backend/.env

# 4. If .env shows up in git status:
git rm --cached backend/.env
git commit -m "Remove .env from tracking"
```

---

## After You Fix Credentials

- [ ] All hardcoded credentials replaced with placeholders
- [ ] Tested `git status` - .env not listed
- [ ] Verified .gitignore is working
- [ ] README.md has instructions for users to add their own credentials
- [ ] .env.example created with template values

---

## Safe to Upload When:

✅ No real passwords in any file
✅ No API keys visible in code
✅ No database connection strings in code
✅ .env file is in .gitignore
✅ .env.example is created
✅ README has setup instructions

---

## Emergency: If You Accidentally Upload Secrets

If you accidentally push real credentials:

```bash
# 1. Immediately change all exposed credentials
# - Change database password
# - Rotate API keys
# - Update MQTT passwords
# - Generate new webhook secrets

# 2. Remove from Git history
git filter-branch --force --index-filter \
  "git rm --cached --ignore-unmatch backend/.env" \
  --prune-empty --tag-name-filter cat -- --all

# 3. Force push
git push origin --force --all

# 4. Consider making the repo private temporarily
```

**Better Solution:** Delete the repository and create a new one with cleaned files.

---

## Contact for Help

If you're unsure about any file, better to be safe:
1. Make the repository private first
2. Upload
3. Review on GitHub
4. Make public after verification

---

**Remember:** It's easier to prevent a leak than to fix it after!

Once credentials are public, consider them compromised forever (even if you delete them later - they're in Git history).
