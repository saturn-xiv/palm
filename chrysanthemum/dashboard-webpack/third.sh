#!/bin/bash

set -e

npm install --save react react-dom
npm install --save-dev typescript @types/react @types/react-dom \
    webpack webpack-cli webpack-dev-server \
    html-webpack-plugin ts-loader css-loader style-loader

echo 'done.'
