gWebView2
 * The native bridge bootstrap.
 * Injected via AddScriptToExecuteOnDocumentCreated, so it runs before any
 * script the page loads 
 including module-level native calls made during
 * import, before React mounts.
 * Installs window.__RETRAC_NATIVE__ 
 the transport src/native/ipc.ts talks
 * to 
 plus the drag and resize handlers a frameless window needs. That is the
 * whole surface; everything else the UI needs is a registered command.
 * This file is not bundled with the frontend. The build compiles it into the
 * launcher as a string literal, so editing it is a rebuild of the launcher,
 * not of the web app.
(function () {
  if (window.__RETRAC_NATIVE__) return;
  var nextRequestId = 1;
  var pending = {};
  var nextCallbackId = 1;
  var callbacks = {};
  // Window starts resizable 
 see WS_THICKFRAME in LauncherWindow::Create.
  var resizable = true;
  function registerCallback(handler, once) {
    var id = nextCallbackId++;
    callbacks[id] = function (data) {
      if (once) delete callbacks[id];
      return handler && handler(data);
    };
    return id;
  function unregisterCallback(id) {
    delete callbacks[id];
  function runCallback(id, data) {
    var cb = callbacks[id];
    if (cb) cb(data);
  function invoke(cmd, args) {
    // Mirror the window's resizable state so the edge cursors match it.
    if (cmd === 'window.set_resizable') resizable = !!(args && args.resizable);
    return new Promise(function (resolve, reject) {
      var id = nextRequestId++;
      pending[id] = { resolve: resolve, reject: reject };
      window.chrome.webview.postMessage({
        __native_bridge__: true,
        id: id,
        cmd: cmd,
        args: args || {},
      });
    });
  window.chrome.webview.addEventListener('message', function (event) {
    var msg = event.data;
    if (!msg || !msg.__native_bridge__) return;
    if (msg.type === 'response') {
      var p = pending[msg.id];
      if (!p) return;
      delete pending[msg.id];
      if (msg.ok) p.resolve(msg.data);
      else p.reject(msg.error);
    } else if (msg.type === 'event') {
      runCallback(msg.callbackId, msg.data);
    }
  });
  window.__RETRAC_NATIVE__ = {
    invoke: invoke,
    registerCallback: registerCallback,
    unregisterCallback: unregisterCallback,
  };
  // Dragging the frameless window: any element marked [data-drag-region].
  //
  // Only the element actually clicked counts, not its ancestors 
 the title
  // bar carries the attribute but the minimise/close buttons nested inside
  // it do not, so climbing with closest() would start a drag when those are
  // clicked.
  document.addEventListener('mousedown', function (event) {
    if (event.button !== 0) return;
    var target = event.target;
    if (!target || !target.hasAttribute) return;