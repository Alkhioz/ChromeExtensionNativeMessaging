// This runs when you click the extension icon
chrome.action.onClicked.addListener((tab) => {
  console.log("Connecting to native host...");
  
  chrome.runtime.sendNativeMessage(
    "com.sample.native.test",
    { name: "Test User" },
    (response) => {
      if (chrome.runtime.lastError) {
        console.error("Native Host Error:", chrome.runtime.lastError.message);
      } else {
        console.log("Success! Host response:", response.reply);
      }
    }
  );
});