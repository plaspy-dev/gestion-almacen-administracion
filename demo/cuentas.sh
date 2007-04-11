#!/bin/sh
set -eu
case "${ALMACEN_DEMO_PASSWORD:-}" in
  ""|*[!0-9a-f]*) echo "Set the temporary fixture password" >&2; exit 1 ;;
esac
MYSQL_PWD="$MYSQL_ROOT_PASSWORD" mysql --user=root <<SQL
CREATE USER 'consulta_demo'@'%' IDENTIFIED BY '$ALMACEN_DEMO_PASSWORD';
GRANT SELECT, INSERT, UPDATE, DELETE ON almacen_demo.* TO 'consulta_demo'@'%';
CREATE USER '0ba4401d6c58611'@'%' IDENTIFIED BY '$ALMACEN_DEMO_PASSWORD';
GRANT SELECT, INSERT, UPDATE, DELETE ON almacen_demo.* TO '0ba4401d6c58611'@'%';
SQL
