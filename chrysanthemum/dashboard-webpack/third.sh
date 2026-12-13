#!/bin/bash

set -e

npm install --save react react-dom
npm install --save-dev webpack webpack-cli webpack-dev-server html-webpack-plugin \
  @babel/core @babel/preset-env @babel/preset-react @babel/preset-typescript babel-loader \
  style-loader css-loader \
  typescript @types/react @types/react-dom

echo 'done.'
