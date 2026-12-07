# QGHS CONNECT — Docker and Firewall Deployment

This setup packages the current Node/Express prototype in Docker and places Nginx in front of it. This is a deployment baseline, not a production security certification.

## Included

- Dockerfile builds the Node.js app image and runs it as the unprivileged node user.
- docker-compose.yml starts the app and Nginx proxy; the app port stays private to the Docker network and demo data uses a named volume.
- nginx/default.conf adds basic response security headers, API request-rate limiting, dotfile blocking, and method restrictions.
- The proxy binds to 127.0.0.1:8080 by default, so it is not directly exposed to the public internet.

## Run locally

Install Docker Desktop (Windows/macOS) or Docker Engine plus the Compose plugin (Linux). From this folder:

~~~sh
docker compose up --build -d
docker compose ps
docker compose logs -f
~~~

Open http://localhost:8080. Check health:

~~~sh
curl http://127.0.0.1:8080/api/health
~~~

Stop containers:

~~~sh
docker compose down
~~~

The named volume qghs_data remains when containers stop. To intentionally remove demo data too, use docker compose down -v.

## Host firewall (Ubuntu / Debian with UFW)

Use your hosting provider's firewall/security-group controls as well as the host firewall. Before enabling UFW, confirm SSH access and allow your actual SSH port so you do not lock yourself out.

Example for a server using standard SSH, HTTP, and HTTPS:

~~~sh
sudo ufw allow OpenSSH
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw deny 3000/tcp
sudo ufw deny 8080/tcp
sudo ufw enable
sudo ufw status verbose
~~~

Keep application port 3000 and local proxy port 8080 unavailable from the public internet. Compose deliberately does not publish port 3000 and binds 8080 to loopback only. Put a TLS-enabled host reverse proxy (for example, host Nginx or Caddy) in front of 127.0.0.1:8080, then allow only ports 80/443 publicly. If your SSH port is not 22, replace the OpenSSH rule with the correct restricted SSH rule.

**Docker firewall warning:** Docker-published ports can interact with or bypass some UFW rules depending on how they are published and the host's iptables/nftables configuration. This Compose setup avoids publishing the Node API and binds the test proxy to loopback. Do not change the binding to 0.0.0.0 or publish the app port without reviewing Docker's firewall behavior and your cloud firewall. Test access from another network after deployment.

## Before public / school deployment

The existing API is still a prototype: it uses a JSON file, permissive CORS in the Express server, demo fingerprint enrollment, and does not yet provide real sensor enrollment or secure user authentication. Nginx headers and a host firewall do not fix those application-level issues.

Before using real student records:
1. Replace JSON-file storage with a managed persistent database and transactional attendance writes.
2. Implement authentication, role-based authorization, CSRF protection where applicable, server-side validation, audit logs, backups, and retention controls.
3. Restrict CORS to the exact trusted website origin; never use wildcard CORS with credentials.
4. Implement authenticated ESP32/sensor-to-server communication; do not accept student IDs supplied by an unauthenticated browser as proof of a fingerprint.
5. Configure HTTPS with valid certificates at the public reverse proxy and redirect HTTP to HTTPS.
6. Keep secrets outside the image and repository; use the host's secret/environment configuration.
7. Review student-data privacy requirements and obtain school authorization before collecting real records or biometric data.

The current Docker stack is for repeatable testing and controlled deployment preparation. It does not turn simulated fingerprint enrollment into real fingerprint capture.
