#!/bin/bash

set -e

npm install --save react react-dom
npm install --save-dev webpack webpack-cli webpack-dev-server html-webpack-plugin \
    @babel/core @babel/preset-env @babel/preset-react @babel/preset-typescript babel-loader \
    style-loader css-loader \
    typescript @types/react @types/react-dom
npm install --save @mui/material@next @mui/icons-material@next @mui/lab@next \
    @emotion/react @emotion/styled \
    @fontsource/inter @fontsource/roboto \
    react-router react-intl \
    remark-gfm react-markdown @mdxeditor/editor \
    slate slate-history slate-react \
    @graphiql/react \
    react-hook-form zod @hookform/resolvers \
    usehooks-ts \
    jose dayjs video.js \
    qrcode @types/qrcode \
    @reduxjs/toolkit react-redux \
    js-cookie @types/js-cookie jwt-decode \
    flatbuffers@25.2.10 google-protobuf @types/google-protobuf grpc-web

echo 'done.'
