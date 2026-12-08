#!/usr/bin/env bash
# Generates a local self-signed CA and Mosquitto broker keypair in gitignored keys/.
set -euo pipefail

cd "$(git rev-parse --show-toplevel)"
mkdir -p keys
chmod 700 keys

if [ ! -f keys/ca.key ]; then
  openssl genrsa -out keys/ca.key 2048
  openssl req -x509 -new -nodes -key keys/ca.key -sha256 -days 3650 \
    -subj "/CN=Shiftnote Local CA" -out keys/ca.crt
fi

if [ ! -f keys/broker.key ]; then
  openssl genrsa -out keys/broker.key 2048
  openssl req -new -key keys/broker.key -subj "/CN=localhost" -out keys/broker.csr
  cat > keys/broker.ext <<'EOF'
subjectAltName = DNS:localhost,DNS:mosquitto,IP:127.0.0.1
extendedKeyUsage = serverAuth
EOF
  openssl x509 -req -in keys/broker.csr -CA keys/ca.crt -CAkey keys/ca.key \
    -CAcreateserial -out keys/broker.crt -days 825 -sha256 -extfile keys/broker.ext
  rm -f keys/broker.csr keys/broker.ext
fi

{
  echo "#ifndef SHIFTNOTE_CA_CERT_H"
  echo "#define SHIFTNOTE_CA_CERT_H"
  echo "static const char SHIFTNOTE_CA_CERT_PEM[] ="
  sed 's/.*/"&\\n"/' keys/ca.crt
  echo ";"
  echo "#endif /* SHIFTNOTE_CA_CERT_H */"
} > keys/ca_cert.h

chmod 600 keys/ca.key keys/broker.key
echo "Generated local TLS certificates in keys/."
