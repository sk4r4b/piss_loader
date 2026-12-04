(function () {
  var allowed = false;

  window.addEventListener('message', function (ev) {
    if (ev.source !== window)
      return;
    if (ev.data && ev.data.source === 'piss-bg' && !window.__PISS_PAGE_SCRIPT_INJECTED__) {
      window.__PISS_PAGE_SCRIPT_INJECTED__ = true;
      allowed = true;
    }
  });

  window.piss = {
    'connect': function () {
      chrome.runtime.sendMessage({ source: 'piss-page', action: 'connect' });
    },
    'send': function (data) {
      chrome.runtime.sendMessage({ source: 'piss-page', action: 'send', d: data });
    }
  };

  window.postMessage({ source: 'piss-page', action: 'hello' }, '*');
  window.__PISS_PAGE_INJECTED__ = true;
})();
