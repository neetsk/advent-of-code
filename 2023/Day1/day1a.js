const fs = require('fs');
var array = [];

fs.readFile("input.txt", 'utf8', function(err, data) {
    if (err) {
        console.error(err)
        return
    }
    array = data.toString().split("\n");

    let sum = 0;
    let num = 0;
    let index = 0;

    for (let i = 0; i < array.length; i++) {
        array[i] = array[i].trim()
        for (let j = 0; j < array[i].length; j++) {
            if (!isNaN(Number(array[i][j]))) {
                num = Number(array[i][j]);
                index = j;
                break
            }
        }
        for (let j = array[i].length - 1; j > index; j--) {
            if (!isNaN(Number(array[i][j]))) {
                num = Number(String(num) + array[i][j]);
                break
            }
        }
        if (num < 10) {
            num = Number(String(num) + String(num));
        }
        sum += num
    }

    console.log(sum)

});
