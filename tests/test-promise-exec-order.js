import assert from 'tjs:assert';

// Test 1: A script that dispatches an event is still running, so promise jobs
// wait for it. Browsers and Node agree on this order for dispatchEvent().
const order = [];
const target = new EventTarget();

target.addEventListener('test', () => {
    order.push(1);
    Promise.resolve().then(() => order.push(3));
});
target.addEventListener('test', () => {
    order.push(2);
    Promise.resolve().then(() => order.push(4));
});

target.dispatchEvent(new Event('test'));
assert.eq(order.join(','), '1,2', 'no promise job runs inside dispatchEvent');

// Nor inside abort(), which dispatches an event.
const controller = new AbortController();
const aborted = [];

controller.signal.addEventListener('abort', () => {
    Promise.resolve().then(() => aborted.push('job'));
});
controller.abort();
aborted.push('after abort()');

await null;
assert.eq(order.join(','), '1,2,3,4', 'they run once the script yields');
assert.eq(aborted.join(','), 'after abort(),job', 'abort() returns before promise jobs run');

// Test 2: Microtasks from setTimeout callbacks run before the next timer.
const timerOrder = [];

await new Promise(resolve => {
    setTimeout(() => {
        timerOrder.push('a');
        Promise.resolve().then(() => timerOrder.push('b'));
    }, 0);
    setTimeout(() => {
        timerOrder.push('c');
        Promise.resolve().then(() => {
            timerOrder.push('d');
            resolve();
        });
    }, 0);
});

assert.eq(timerOrder.join(','), 'a,b,c,d', 'microtasks drain between timers');
