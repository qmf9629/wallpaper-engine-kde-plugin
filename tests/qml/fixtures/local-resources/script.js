window.localResources = {scriptLoaded: true, imageWidth: 0, imageHeight: 0, drawn: false};
const image = document.getElementById("localImage");
function drawLocalImage() {
    window.localResources.imageWidth = image.naturalWidth;
    window.localResources.imageHeight = image.naturalHeight;
    try {
        document.getElementById("localCanvas").getContext("2d").drawImage(image, 0, 0);
        window.localResources.drawn = true;
    } catch (error) {
        window.localResources.error = String(error);
    }
}
image.onload = drawLocalImage;
image.onerror = () => { window.localResources.error = "Local image failed to load"; };
if (image.complete && image.naturalWidth > 0) drawLocalImage();
