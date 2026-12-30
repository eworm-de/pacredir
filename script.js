/* javascript for pacredir */

/* extract body from document */
function getBody(doc) {
	var newdoc = new DOMParser().parseFromString(doc, "text/html");
	return newdoc.body.innerHTML;
}

/* get version */
function getVersion() {
	return document.getElementById('version').value;
}

/* reload the body */
function reload() {
	if (document.hidden == true)
		return;

	var version = getVersion();

	var xhr = new XMLHttpRequest();
	xhr.onreadystatechange = function() {
		if (xhr.readyState < 4)
			return;

		if (xhr.status != 200) {
			document.getElementById('stale').style.display = 'block';
			return;
		}

		document.body.innerHTML = getBody(xhr.responseText);

		if (getVersion() != version)
			window.location.reload();
	};

	xhr.open("GET", "", true);
	xhr.send(null);
}

/* add event listener for visibility change and set interval */
function init() {
	document.addEventListener("visibilitychange", function() {
		reload();
	});

	setInterval(reload, 20000);
}
