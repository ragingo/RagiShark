'use strict';

const presets = [
  ['@babel/preset-env'],
  ['@babel/preset-typescript'],
  ['@babel/preset-react', {
    development: false
  }]
];

module.exports = {
  presets
};
