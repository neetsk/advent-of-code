const fs = require('fs');
var array = [];

fs.readFile("input.txt", 'utf8', function(err, data) {
    if (err) {
        console.error(err)
        return
    }
    array = data.toString().split("\n");

    let nums = ['one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine'];
    let start = ['o', 't', 'f', 's', 'e', 'n'];
    let numv = [1,2,3,4,5,6,7,8,9];

    let sum = 0;
    let num = 0;
    let index = 0;

    let stack = []

    for (let i = 0; i < array.length; i++) {
        array[i] = array[i].trim()
        for (let j = 0; j < array[i].length; j++) {
            if (!isNaN(Number(array[i][j]))) {
                num = Number(array[i][j]);
                index = j;
                break
            } else {
                stack.push(array[i][j])
                s = stack.join()
                let found = false;
                for (let k = 0; k < nums.length; k++) {
                    if (s == nums[k].substring(0, s.length)) {
                        found = true;
                        if (s.length == nums[k].length) {
                            num = numv[k]
                            index = j;
                            break
                        }
                    }
                }
                if (!found) {
                    stack.shift();
                    while (true) {
                        for (let k = 0; k < start.length; k++) {
                            if (stack[0] == start[k]) {

                            }
                        }
                    }
                }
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
